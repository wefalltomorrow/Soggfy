#include "../native/hook_rollback.h"

#include <cassert>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

int main() {
    hooks::RollbackStatus clean;
    clean.ObserveDisable(true);
    clean.ObserveRemove(true);
    clean.ObserveQuiescence(true);
    assert(clean.CanRelease());

    hooks::RollbackStatus live_hook;
    live_hook.ObserveDisable(false);
    live_hook.ObserveRemove(true);
    live_hook.ObserveQuiescence(true);
    assert(!live_hook.CanRelease());

    hooks::RollbackStatus stuck_trampoline;
    stuck_trampoline.ObserveDisable(true);
    stuck_trampoline.ObserveRemove(false);
    stuck_trampoline.ObserveQuiescence(true);
    assert(!stuck_trampoline.CanRelease());

    hooks::RollbackStatus active_callback;
    active_callback.ObserveDisable(true);
    active_callback.ObserveRemove(true);
    active_callback.ObserveQuiescence(false);
    assert(!active_callback.CanRelease());

    hooks::CallbackCounter counter;
    assert(counter.Active() == 0);
    assert(hooks::WaitForCallbacksToDrain(counter, 0, [] {}));

    std::mutex callback_mutex;
    std::condition_variable callback_changed;
    unsigned entered = 0;
    bool release = false;
    auto callback = [&] {
        auto guard = counter.Enter();
        std::unique_lock<std::mutex> lock(callback_mutex);
        ++entered;
        callback_changed.notify_all();
        callback_changed.wait(lock, [&] { return release; });
    };
    std::thread first(callback);
    std::thread second(callback);
    {
        std::unique_lock<std::mutex> lock(callback_mutex);
        const bool both_entered = callback_changed.wait_for(
            lock, std::chrono::seconds(1), [&] { return entered == 2; });
        assert(both_entered);
    }
    assert(counter.Active() == 2);

    unsigned polls = 0;
    const bool drained = hooks::WaitForCallbacksToDrain(
        counter, 100, [&] {
            if (++polls == 3) {
                {
                    std::lock_guard<std::mutex> lock(callback_mutex);
                    release = true;
                }
                callback_changed.notify_all();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        });
    first.join();
    second.join();
    assert(drained);
    assert(polls >= 3);
    assert(counter.Active() == 0);

    hooks::CallbackCounter stuck_counter;
    std::mutex stuck_mutex;
    std::condition_variable stuck_changed;
    bool stuck_entered = false;
    bool release_stuck = false;
    std::thread stuck([&] {
        auto guard = stuck_counter.Enter();
        std::unique_lock<std::mutex> lock(stuck_mutex);
        stuck_entered = true;
        stuck_changed.notify_all();
        stuck_changed.wait(lock, [&] { return release_stuck; });
    });
    {
        std::unique_lock<std::mutex> lock(stuck_mutex);
        const bool entered = stuck_changed.wait_for(
            lock, std::chrono::seconds(1), [&] { return stuck_entered; });
        assert(entered);
    }
    assert(stuck_entered);
    assert(stuck_counter.Active() == 1);

    const bool timed_out = hooks::WaitForCallbacksToDrain(
        stuck_counter, 3, [] {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        });
    hooks::RollbackStatus timed_out_rollback;
    timed_out_rollback.ObserveDisable(true);
    timed_out_rollback.ObserveRemove(true);
    timed_out_rollback.ObserveQuiescence(timed_out);
    assert(!timed_out);
    assert(stuck_counter.Active() == 1);
    assert(!timed_out_rollback.CanRelease());

    {
        std::lock_guard<std::mutex> lock(stuck_mutex);
        release_stuck = true;
    }
    stuck_changed.notify_all();
    stuck.join();
    assert(stuck_counter.Active() == 0);
    assert(!timed_out_rollback.CanRelease());
}
