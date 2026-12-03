#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
mkdir -p build
python3 tests/validation_worker_digest_test.py
python3 tests/validation_worker_imports_test.py
python3 tools/build_png_validation_test.py build/png-validation
build/png-validation/png-validation-test.exe
python3 tests/png_validation_decode_test.py build/png-validation/png-validation-test.exe
python3 tools/build_jpeg_validation_test.py build/jpeg-validation
build/jpeg-validation/jpeg-validation-test.exe
python3 tests/jpeg_validation_decode_test.py build/jpeg-validation/jpeg-validation-test.exe
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/mp3_layout_test.cpp native/compressed_buffer.cpp -o build/mp3-layout-test
build/mp3-layout-test
python3 tests/mp3_layout_decode_test.py build/mp3-layout-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -pthread tests/log_queue_test.cpp -o build/log-queue-test
build/log-queue-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -pthread tests/client_playback_test.cpp native/rich_metadata.cpp native/ogg_history_core.cpp -o build/client-playback-test
build/client-playback-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -pthread tests/decoder_context_test.cpp tests/decoder_context_probe.cpp -o build/decoder-context-test
build/decoder-context-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/hook_init_state_test.cpp -o build/hook-init-state-test
build/hook-init-state-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/hook_installation_test.cpp -o build/hook-installation-test
build/hook-installation-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -pthread tests/hook_rollback_test.cpp -o build/hook-rollback-test
build/hook-rollback-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/cef_identity_test.cpp -o build/cef-identity-test
build/cef-identity-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/cef_menu_capability_test.cpp -o build/cef-menu-capability-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/cef_request_filter_core_test.cpp native/cef_request_filter_core.cpp -o build/cef-request-filter-core-test
build/cef-request-filter-core-test
build/cef-menu-capability-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/module_pending_test.cpp -o build/module-pending-test
build/module-pending-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/pe_imports_test.cpp native/pe_imports.cpp -o build/pe-imports-test
build/pe-imports-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/spotify_hook_discovery_test.cpp native/spotify_hook_discovery.cpp -o build/spotify-hook-discovery-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/playback_speed_discovery_test.cpp native/playback_speed_discovery.cpp -o build/playback-speed-discovery-test
build/playback-speed-discovery-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/playback_speed_compat_test.cpp native/playback_speed_compat.cpp -o build/playback-speed-compat-test
build/playback-speed-compat-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/playback_speed_pcm_test.cpp -o build/playback-speed-pcm-test
build/playback-speed-pcm-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/playback_speed_policy_test.cpp -o build/playback-speed-policy-test
build/playback-speed-policy-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/playback_speed_probe_test.cpp -o build/playback-speed-probe-test
build/playback-speed-probe-test
build/spotify-hook-discovery-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/history_core_test.cpp native/ogg_history_core.cpp -o build/history-core-test
build/history-core-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/media_position_core_test.cpp native/ogg_history_core.cpp -o build/media-position-core-test
build/media-position-core-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/repeat_identity_test.cpp native/ogg_history_core.cpp -o build/repeat-identity-test
build/repeat-identity-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/vorbis_comments_test.cpp -o build/vorbis-comments-test
build/vorbis-comments-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/picture_envelope_test.cpp -o build/picture-envelope-test
build/picture-envelope-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/metadata_refresh_plan_test.cpp native/rich_metadata.cpp -o build/metadata-refresh-plan-test
build/metadata-refresh-plan-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/listen_metadata_test.cpp native/ogg_history_core.cpp -o build/listen-metadata-test
build/listen-metadata-test
gcc -std=c11 -O2 -I native/vendor/libogg/include -c native/vendor/libogg/src/framing.c -o build/ogg-framing-test.o
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -I native/vendor/libogg/include \
    tests/metadata_refresh_container_test.cpp native/rich_metadata.cpp native/flac_history_core.cpp native/compressed_buffer.cpp native/ogg_tags.cpp native/ogg_history_core.cpp build/ogg-framing-test.o -o build/metadata-refresh-container-test
build/metadata-refresh-container-test
bash tools/build_vorbis_validation_test.sh build/vorbis-validation
python3 tools/build_flac_validation_test.py build/flac-validation
python3 tests/metadata_refresh_decode_test.py build/metadata-refresh-container-test ffmpeg build/vorbis-validation/vorbis-validation-test.exe build/flac-validation/flac-validation-test.exe
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I native/vendor/libogg/include \
    tests/ogg_tags_test.cpp native/ogg_tags.cpp native/ogg_history_core.cpp build/ogg-framing-test.o -o build/ogg-tags-test
build/ogg-tags-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/library_layout_test.cpp native/library_layout.cpp -o build/library-layout-test
build/library-layout-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/classic_path_match_test.cpp native/classic_path_match.cpp native/library_layout.cpp -o build/classic-path-match-test
build/classic-path-match-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I native/vendor/libogg/include \
    tests/flac_history_test.cpp native/flac_history_core.cpp native/compressed_buffer.cpp native/ogg_tags.cpp native/ogg_history_core.cpp build/ogg-framing-test.o -o build/flac-history-test
build/flac-history-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I native/vendor/libogg/include \
    tests/capture_association_test.cpp native/flac_history_core.cpp native/compressed_buffer.cpp native/ogg_tags.cpp native/ogg_history_core.cpp build/ogg-framing-test.o -o build/capture-association-test
build/capture-association-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/compressed_buffer_test.cpp native/compressed_buffer.cpp -o build/compressed-buffer-test
build/compressed-buffer-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/compressed_buffer_allocation_test.cpp native/compressed_buffer.cpp -o build/compressed-buffer-allocation-test
build/compressed-buffer-allocation-test

g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/rich_metadata_test.cpp native/rich_metadata.cpp -o build/rich-metadata-test
build/rich-metadata-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/recording_identity_test.cpp native/ogg_history_core.cpp -o build/recording-identity-test
build/recording-identity-test
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/bounded_queue_test.cpp -o build/bounded-queue-test
build/bounded-queue-test
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror -pthread tests/stream_dump_queue_test.cpp -o build/stream-dump-queue-test
build/stream-dump-queue-test
python3 tests/stream_dump_replay_test.py
g++ -std=c++17 -O2 -UNDEBUG -Wall -Wextra -Werror tests/retry_schedule_test.cpp -o build/retry-schedule-test
build/retry-schedule-test
for script in native/ui/classic_core.js native/ui/classic_settings.js native/ui/classic_status.js native/ui/classic_recovery.js native/ui/classic_canvas.js native/ui/classic_m3u.js native/ui/classic_context.js native/ui/classic_boot.js; do
    node --check "$script"
done
node tests/metadata_collector_test.js
node tests/client_playback_collector_test.js
node tests/classic_status_icons_test.js
node tests/classic_row_binding_test.js
node tests/classic_skip_downloaded_test.js
node tests/classic_status_protocol_test.js
node tests/classic_m3u_test.js
node tests/classic_context_test.js
python3 tests/package_release_test.py
node tests/classic_log_level_test.js
node tests/classic_speed_limit_test.js
node tests/classic_player_discovery_test.js
node tests/classic_cached_player_skip_test.js
node tests/classic_recovery_test.js
node tests/classic_recovery_native_state_test.js
node tests/classic_recovery_pause_safety_test.js
node tests/classic_recovery_async_reset_test.js

python3 tests/create_cache_fixtures.py build/cache-fixtures
g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/cached_metadata_test.cpp native/cached_metadata.cpp native/rich_metadata.cpp -o build/cached-metadata-test
build/cached-metadata-test

g++ -std=c++17 -O2 -Wall -Wextra -Werror -I native/vendor/libogg/include tests/playback_quality_test.cpp native/playback_quality.cpp native/flac_history_core.cpp native/compressed_buffer.cpp native/ogg_tags.cpp native/ogg_history_core.cpp build/ogg-framing-test.o -o build/playback-quality-test
build/playback-quality-test

g++ -std=c++17 -O2 -Wall -Wextra -Werror tests/existing_quality_core_test.cpp native/ogg_history_core.cpp -o build/existing-quality-core-test
build/existing-quality-core-test
