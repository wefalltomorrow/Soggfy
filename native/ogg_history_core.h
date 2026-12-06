#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace history {
struct Page {
    uint32_t serial = 0, sequence = 0, rate = 0, bitrate = 0;
    int64_t granule = -1;
    uint8_t flags = 0, channels = 0;
    bool vorbis_start = false;
};
bool ParsePage(const uint8_t* bytes, size_t length, Page& out);
enum class Result { Ignore, Replay, Begin, Append, Complete, Invalid };
struct Stream {
    bool active = false, complete = false;
    uint32_t serial = 0, next = 0, rate = 0, pages = 0, bitrate = 0;
    uint8_t channels = 0;
    int64_t samples = -1;
    Result Push(const uint8_t* bytes, size_t length);
    double Duration() const { return rate && samples > 0 ? double(samples) / rate : 0; }
};
// Media positions must be extrapolated from the public timeline timestamp.
// Completed identity is returned once per observed playback instance. A reset
// at a natural end waits for a delayed title or a confirmed same-title repeat.
enum class ListenPhase { Tracking, AwaitingIdentity, ProvisionalRepeat };
enum class ListenReject {
    None,
    StartTooLate,
    ClockDiscontinuity,
    PositionRewind,
    PositionAhead,
    DurationChanged,
    InvalidObservation,
    IdentityUnresolved
};
const char* ListenRejectName(ListenReject reason);
struct Listen {
    std::string identity;
    double start_time = 0, last_time = 0, last_position = 0, duration = 0;
    double identity_time = 0;
    uint64_t generation = 0, completed_generation = 0;
    double completed_start = 0, completed_time = 0, completed_duration = 0;
    ListenPhase phase = ListenPhase::Tracking;
    double wrap_time = 0, wrap_start = 0, wrap_position = 0, wrap_length = 0;
    double wrap_last_time = 0, wrap_last_position = 0, wrap_rate = 1;
    double last_expected = 0, last_elapsed = 0, last_tolerance = 0, last_rate = 1;
    double near_end_pause_time = 0, near_end_pause_position = 0;
    double near_end_pause_projected_position = 0;
    bool eligible = false, playing = false, transient = false, pending_start = false;
    bool near_end_pause_pending = false, near_end_pause_advanced = false;
    ListenReject reject = ListenReject::None;
    void Invalidate(ListenReject reason=ListenReject::ClockDiscontinuity);
    std::string Observe(const std::string& key, double position, double length,
                        bool is_playing, double time, double playback_rate=1.0,
                        bool exact_identity=false);
};
}
