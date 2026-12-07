#include "../native/playback_speed_compat.h"
#include <cassert>
using namespace history;

int main() {
    assert(PlaybackSpeedVersionSupported(1,3,1,234));
    assert(!PlaybackSpeedVersionSupported(1,3,3,264));
    assert(!PlaybackSpeedVersionSupported(1,3,0,277));
    assert(!PlaybackSpeedVersionSupported(1,2,94,583));
    // Floggfy reports these newer client builds, but their decoder ABI has
    // not been validated for Soggfy's playback-speed hook. Keep fail-closed.
    assert(!PlaybackSpeedVersionSupported(1,3,10,2586));
    assert(!PlaybackSpeedVersionSupported(1,3,11,2657));
    assert(!PlaybackSpeedVersionSupported(1,3,12,2778));
    assert(!PlaybackSpeedVersionSupported(2,0,0,0));
}
