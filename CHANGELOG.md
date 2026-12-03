# Changelog

## 3.0.0-rc.88

- Allow a short, bounded delay between a confirmed near-end pause and the next playback identity so a lagging client media clock does not discard a complete capture; test delayed and expired transitions.
- Fence Classic recovery retries and skip decisions to the playback identity that created them.
- Select the stall-recovery Next API by availability so an undefined PlayerAPI return cannot issue a second skip; cover both dispatch paths.
- Bind failed-write cleanup to the original open file handle so a replacement at the old path is preserved.
- Accept GNU and LLVM x64 PE metadata in helper-import verification while retaining the strict system-runtime allowlist.
- Review Floggfy v1.4.1 selectively; keep native MP3 capture and saved-file metadata refresh disabled pending pinned-client and lifecycle evidence.
- Pass all four CI jobs in runs 263 through 266; independently verify the run-266 RC88 package and record its hashes and remaining acceptance gates in MILESTONES.md.

## 3.0.0-rc.87

- Add bounded PNG/JPEG decoding to the build-pinned validation helper with an explicit image reply protocol.
- Share supervised execution with audio validation; artwork receives a 4 MiB input cap, 128 MiB process limit, cancellation and deadlines.
- Include pinned image-codec licenses and exercise valid images, malformed input and worker faults on Windows.
- Keep saved-file metadata refresh and artwork replacement disabled pending provenance and filesystem preservation.

## 3.0.0-rc.86

- Reject converter stderr errors even when FFmpeg returns success; retain originals in native and manual workflows.
- Monitor a fixed error pipe, terminate error-producing converter jobs and restrict inherited handles.
- Test single-byte and pipe-filling diagnostics during encoding and validation on native Windows and both PowerShell versions.

## 3.0.0-rc.82

- Build the validation helper from pinned Vorbis/FLAC sources, finalize and inspect its dependencies before compiling its hash into the DLL.
- Package identical helpers for automatic and launcher modes with codec licenses and checksums.
- Install helpers under build-hash filenames; retain earlier builds for rollback and reject conflicting contents.
- Extend installer rollback and uninstall ownership tests to helper deployment.
- Keep saved-recording rewriting disabled pending filesystem preservation, artwork policy and production coordination.

## 3.0.0-rc.81

- Retain validated cached line-synchronized lyrics without downgrading them to matching plain text.
- Add owned native-recording inspection, minimal text/lyrics planning and independent output verification.
- Add pinned full Vorbis/FLAC payload validators and a resource-limited Windows validation worker prototype.
- Exercise held-identity publication, rollback and settings-generation fencing in isolated Windows fixtures.
- Join inspection, isolated decoding, exact coverage checks and verified staging in an offline preparation path.
- Keep saved-recording rewriting and the worker out of production pending filesystem preservation and deployment work.

## 3.0.0-rc.80

- Share bounded Vorbis-comment parsing across Ogg/FLAC tags and native recording identity.
- Reject oversized output and comment counts that the readers cannot accept.
- Preserve raw vendor/field data in the shared representation; add round-trip and boundary tests.
- Separate completed in-memory metadata work from the unfinished saved-recording refresh milestone.

## 3.0.0-rc.79

- Include final corroborated metadata at same-instance completion and refresh pending candidates.
- Fence refreshes by exact client URI/playback ID and listen generation; preserve completed coverage.
- Retain optional fields when temporarily absent, without an extra active artwork copy.
- Exercise the portable snapshot/refresh policy in native, Windows and sanitizer suites.

## 3.0.0-rc.78

- Reject stale Classic queue lookups/events after playback identity or skip policy changes.
- Preserve per-entry reservations and ordinary same-instance timeline updates.
- Add playback-transition and collector position/clock regression coverage.

## 3.0.0-rc.77

- Add Classic/INI log levels 0/1/2/4 with legacy flag migration and default level 1.
- Isolate activity and diagnostics in bounded queues/files; count drops and recheck verbosity at drain.
- Add concurrent queue, Windows file-isolation and Classic settings regressions.
- Include both diagnostic tails and restore Unicode punctuation in edited documentation.


## 3.0.0-rc.76 - sanitizer coverage and optional FLAC artwork (test build)

FLAC publication no longer fails when artwork is missing, disabled, oversized or
unsupported. Existing pictures survive when no usable replacement is available;
a valid replacement is inserted once. Compressed audio remains byte-identical.

CI and release builds now require two deterministic Clang ASan/UBSan campaigns
(20,000 mutations each, seeds 4043931417 and 1592594996), plus instrumented
regressions. Valid baseline Ogg, FLAC, ID3 and playback observations are asserted
before truncation/mutation. Models exercise buffers, coverage, decoder scope,
owner conflicts and listening at 1x-30x. This is bounded portable coverage, not
proof of Windows callback races, native playback ownership or live compatibility.

RC75 passed MinGW CI and independent artifact verification. RC76 sanitizer/CI
results remain pending until its workflow finishes. Native identity, podcast
capture, concurrent association and the other MILESTONES.md entries remain open.
Live installation, merge and official release retain separate approval gates.

## 3.0.0-rc.75 - maintenance reliability (test build)

RC75 snapshots and hashes the selected installation directory before xpui repair,
SpotX or Soggfy publication. Failure restores originals and removes new files.
Failed rollback retains recovery files and a manifest. Reparse points are rejected.
The transaction covers installation files, not external changes or crash recovery.

Manual watch conversion coalesces up to 4,096 paths while encoding, reconciles
on startup/overflow/directory changes, and scans every 60 seconds as a fallback.
Classic Generate M3U waits for a correlated native saved/canceled/failed result;
only successful publication reports Saved. Malformed rows reject the whole export.

Local validation includes PowerShell 5.1/7 fault injection and queue tests, real
FFmpeg watch/rename recovery, JavaScript acknowledgements and a Windows native
metadata fixture. MinGW CI and independent package verification remain required.

The RC74 compatibility check searched the wrong module. Upstream discovery works
in the pinned Spotify.dll; playback-ID layout and lifetime remain unverified.
See NATIVE_IDENTITY_AUDIT.md and MILESTONES.md. Live installation, merge and
official release remain separately gated.

## 3.0.0-rc.74 — client playback boundaries (test build)

RC74 adds cached client playback IDs, position, pause/buffering and active-device
flags independently of optional metadata enrichment. Client identity is accepted
only when SMTC labels, duration and position agree. Delayed disagreement waits
up to the existing three-second observation timeout. Explicit IDs distinguish
repeats from same-instance rewinds; missing identity after it was seen cannot
silently fall back to title-only identity.

Unknown/unsupported content, an explicitly inactive device and stale heartbeats
fence capture events on entry and exit. The worker discards pending captures and
listening coverage, including A -> interstitial -> A. Decoder scopes retain their
entry fence; audio callbacks read a lock-free atomic. Downloads-off quality
observation remains bounded. Already-selected publication jobs may finish.

This is client observation, not exact decoder-to-playback binding. Capture/listen
selection still uses timing/duration and known decoder ownership. One-second
polling can miss brief interstitials; preloads, pointer reuse and unscoped callbacks
remain gaps. Missing/inconsistent timeline fields may discard valid recordings.
No claim is made that all ads are isolated or historical pauses/stalls are fixed.

Correction (November 8, 2026): that compatibility check searched Spotify.exe,
the wrong module. Upstream discovery succeeds in the pinned Spotify.dll.
See NATIVE_IDENTITY_AUDIT.md for evidence and remaining validation gaps.

Includes RC63–RC73, Classic UI, file-based status, Unicode/custom/legacy/podcast
paths, strict Ogg/FLAC validation, MP3 320 kbps and 1x–30x. Downloads off stays
at effective 1x and preserves the selection. Full CI and package verification are
required. This candidate does not authorize installation, merge or release.


## 3.0.0-rc.73 — decoder-event isolation (test build)

RC73 rejects Ogg/FLAC callback events whose capture settings changed while the
original decoder call was running. A locked policy snapshot pairs codec enablement
with its epoch. A thread-local scope carries decoder pointer and entry epoch through
nested calls and restores the outer scope on return. Known conflicting owners
discard the active capture. Ogg and FLAC use separate capture namespaces.
Queue-loss generations reject stale callbacks and clear queued backlog after overflow.

This is decoder-event isolation, not a Spotify playback-instance identity bridge.
Unscoped callbacks retain legacy association; pointer reuse, advertisement attribution
and completed-capture/listen association still require separate work and live evidence.
The shared policy lock does no disk I/O, but live decoder latency remains unmeasured.
Historical stalls are not claimed fixed.


## 3.0.0-rc.72 — track identity and album provenance (test build)

- Carry validated album URI through cached/live metadata to native tags; reject
  conflicting track/album identities and avoid cross-album cached enrichment.
- Route verified different-track filename conflicts into Duplicates, preserving
  configured hierarchy with 10/14/22-character track ID suffixes. Reuse matching
  longer suffixes before choosing vacant ones, including converted MP3 copies.
- Read structural Ogg/FLAC comments and MP3 ID3 text tags with bounded reads.
  Classic excludes explicit foreign identities and requires exact tags for duplicates.
- Lock and recheck quality-upgrade destinations, retain the previous complete file
  during publication, and publish without replacing a concurrent creator.
- Preserve audio-stream metadata during native and manual FFmpeg conversion;
  real Ogg-to-MP3 regression exposed the previous metadata loss.
- Keep legacy/custom/podcast paths, Classic controls and 1x–30x behavior.
  Decoder ownership, native podcast MP3 capture and live validation remain separate.

## 3.0.0-rc.71 — upstream safety ports and uninstall ownership (test build)

- Adapt Floggfy v1.3-RC6 buffer allocation recovery: prevent leaks when vector
  growth throws and reuse spare blocks after partial allocation failure.
- Inspect Spotify.exe and Soggfy.dll PE architecture before the launcher stops
  Spotify; reject x86, ARM64, malformed and unreadable inputs.
- Verify installed version.dll against the matching package before uninstall
  touches processes, settings or backups. Lock during verification and recheck
  identity before deleting by handle; Force does not bypass ownership.
- Gate allocation fault injection, launcher preflight and PowerShell 5.1/7
  uninstall regressions. Document remaining Floggfy feature gaps in UPSTREAMS.md.
- Keep the pinned client and Classic UI with 1x–30x controls. Capture architecture
  changes and live playback validation remain separate work.

## 3.0.0-rc.70 — bounded conversion and source protection (test build)

- Bound manual encoding and validation with a shared configurable deadline; supervise
  executable/wrapper descendants in a Windows job, including on parent exit.
- Continue watch processing after a hung converter; preserve failed sources and
  remove temporary outputs when normal timeout cleanup runs.
- Lock fresh native sources throughout conversion, matching retry protection.
- Recheck file identity, size and timestamps before optional deletion, then delete
  by the opened handle in both manual and native conversion.
- Require timeout, child cleanup, Unicode wrapper paths, watcher recovery, source
  replacement and PowerShell 5.1/7 regression checks in CI and release builds.
- Preserve earlier candidates. Live Spotify validation remains required.

## 3.0.0-rc.69 — conversion, queue and export reliability (test build)

- Reject damaged-source encoding, support all built-in AAC fallback aliases, resolve relative manual inputs and reconcile/retry watched files.
- Bound queue waits with per-player ownership and pending-removal reservations. Separate regex and result caches for larger working sets.
- Paginate M3U collections, batch all status requests, reject incomplete responses and preserve prior playlists on failed saves.
- Accept newer coalesced settings saves and read their failure result consistently.
- Preflight installation earlier; retain older packages and replace ZIPs only after successful packaging.
- Extend portable and Windows CI/release gates and document the remaining live-validation limits.

## 3.0.0-rc.68 — large-library lookup and conversion retries (test build)

- Filter impossible filenames before regex matching, retain match caches across unchanged rescans, and recheck unreadable candidates. Extend the benchmark to 32,768 files and 128 queries.
- Bound directory traversal and cooperatively cancel obsolete/expired requests. Report incomplete scans as uncertain instead of authoritative downloaded/missing status.
- Page visible rows beyond 128 and discard obsolete pages. Bind pending queue events to their player, settings, policy and age.
- Validate manual conversion output before original deletion; use MP3 320 kbps, unique temporary files and publication without overwrite.
- Retry conversion of recognized, fully decoded existing Ogg/FLAC files when capture reaches an existing-file branch. Preserve those originals and conflicting destinations.
- Require real FFmpeg tests in the shared Windows maintenance runner and use checked procedure-pointer loading. Preserve RC63–RC67 and the separate live-validation gate.

## 3.0.0-rc.67 — conversion safety and status maintenance (test build)

- Protect native audio when an existing conversion destination is invalid, unreadable or a directory. Fully decode new output before publication and optional original deletion. Retain originals even when a pre-existing output decodes, since its capture identity is unproven.
- Give conversion a size-based deadline and capture cancellation. Supervise FFmpeg and its children through a Windows process job; preserve native audio on failure.
- Correlate status requests/replies, handle empty/late replies and send failures, coalesce duplicate work and bound pending requests/caches. Invalidate on matching-setting/publication changes and expire queue results after three seconds. Retry failed removals with fresh status and discard obsolete queue/player work.
- Verify real readable nonempty files for DONE, including recent publications and ambiguous matches. Preserve Unicode, multiple artists, legacy paths and podcast/custom extensions.
- Separate library lookup from export/Canvas and metadata processing. Reuse bounded compiled expressions and per-index matches, with ten-second external-file reconciliation and scan/compile/match diagnostics.
- Harden bounded Vorbis/FLAC identification without relaxing full capture validation or replacement protection. Add protocol, Windows filesystem/process and malformed-header regression tests to CI/release workflows.
- Retain RC63–RC66 behavior and comparison packages. Automated validation does not establish a fix for random Spotify pauses.

## 3.0.0-rc.66 — repeat instances and delayed titles (test build)

- Confirm a same-title repeat after a natural end, visible timeline reset and one second of continuous playback. Assign separate generations to listens so repeats run normal transition cleanup.
- Reconcile a delayed title within two seconds of the original reset without emitting a second completion or changing the instance's start. Keep completion time, duration and capture ownership tied to the original listen.
- Expose newer raw SMTC backward resets to the accelerated listen tracker while preserving monotonic progress across ordinary timestamp refreshes. Judge elapsed progress using the preceding speed.
- Reject interrupted, stale, invalid or discontinuous repeat evidence. Add bounded transition diagnostics and portable tests at 1x, 2x, 10x and 30x, including pauses, seeks, delayed labels, short tracks and capture ownership.
- Selectively adapt Floggfy's repeat and identity work; retain RC63–RC65 fixes. Synthetic tests do not establish live Repeat One reliability or solve random Spotify pauses. Accelerated repeats without a distinct raw reset may remain unrecognized.

## 3.0.0-rc.65 — retain late capture completion (test build)

- Preserve an unfinished Ogg/FLAC capture across a track transition when a completed, nonignored listen is awaiting it. Retention ends at that listen's existing ten-second deadline and remains inside the shared memory budget.
- Bind retained candidates to their original completed listen; later skips/repeats cannot extend the deadline or take that audio. Release retained buffers when the listen is queued, rejected or expires.
- Wait for a competing retained capture before selecting one ready stream. Reject ambiguous results and unresolved competitors at the deadline. Keep strict codec completeness and the existing -20/+3-second start window.
- Add portable regressions using production cleanup/selection policy, Ogg validation, FLAC coverage and accelerated Listen tracking. RC64 observer and RC63 recovery fixes remain included. Live validation is still required; this does not establish the cause of historical missing-stream failures or random pauses.

## 3.0.0-rc.64 — isolate Windows media reads from capture (test build)

- Move blocking Windows media and artwork reads onto a dedicated observer. The capture worker consumes bounded, sequenced snapshots through a short try-lock.
- Preserve sample timestamps taken before artwork retrieval, the accelerated position clock, selected 1x–30x speed and Downloads-off effective 1x behavior.
- Reject stale, invalid, skipped and obsolete-settings observations; a missing observation still invalidates listen coverage after three seconds. Stop does not wait on Windows and a stopping observer cannot be replaced until it finishes.
- Add a Windows test with a deliberately blocked provider, configuration revision changes and stop/restart checks. Run this focused test in CI and release builds. Add portable 30x timing, delayed-delivery and pause/resume regressions.
- Selectively adapt Floggfy's observer boundary without importing its normal-speed timeline assumptions, network defaults or late-capture/repeat state changes. RC63 recovery fixes remain included. Random pauses and missing-stream association still require investigation and live testing.

## 3.0.0-rc.63 — cancel recovery across asynchronous queue operations (test build)

- Recheck playback state after the real queue lookup and insertion, before a watchdog retry advances playback. A pause during either operation now cancels the pending skip.
- Cancel pending recovery when Downloads is disabled, accelerated recovery becomes unsupported, the track changes, or the PlayerAPI instance changes.
- Observe pause/resume and track changes while queue operations are pending; invalidate old recovery work and preserve the single-operation lock until it settles.
- Reset the retry budget on cancellation and give resumed playback a fresh grace period.
- Add integration regressions using the real reset helper and deliberately delayed queue promises. These changes do not claim to fix decoder stalls or missing stream association.
- Link MinGW's supplied floating-point environment object explicitly to resolve the Windows DLL link failure with the updated CI runtime. Keep the existing msvcrt target.
- Statically link the launcher's MinGW runtime dependencies and check both binaries in CI/release packaging, preventing a missing libwinpthread-1.dll dependency in the all-in-one ZIP.

## 3.0.0-rc.62 — pause-safe recovery and diagnostic logging

- Log actual pause/resume state transitions during accelerated capture, including state evidence (player flags versus UI fallback). Never infer the cause of the pause.
- Recheck track identity **and playback mode** immediately before retry and skip; abort if the player became paused or its state unknown.
- Reset the retry budget on pause and reset the wall-clock watchdog grace period on resume, preventing delayed skips due to earlier pauses.
- Add automated tests for a pause arriving during a watchdog tick, an asynchronous failed reset that leaves the player paused, and contradictory PlayerAPI flags.
- Leave the validated 1x–30x cap, native decoder, MP3 post-processing, on-disk green ticks and Spotify queue skipping unchanged.


## 3.0.0-rc.61 — optional artwork no longer blocks downloads

- Preserve complete audio when an optional Vorbis cover image is missing, oversized or unsupported.
- Keep existing embedded artwork when no valid replacement image is available.
- Apply text metadata while retaining strict Ogg CRC, sequence and EOS validation.
- Extend tagging regression tests and preserve the RC60 1x–30x speed limit and queue skipping.
- Correct the full release package/application version to RC61.


## 3.0.0-rc.60 — 1–30x playback-speed ceiling

- Cap Classic UI slider and typed playback-speed input at 30x (remove 31–50x).
- Treat existing saved preferences above 30x as 30x at startup.
- Enforce the ceiling in native settings, effective-speed policy, PCM decoder, and playback-stall watchdog.
- Add JavaScript and native C++ regressions for the new ceiling, legacy 50x settings and recovery timing.
- Preserve RC59's confirmed queue-skipping fix and the separately tested PR61 multi-artist status changes.


## 3.0.0-rc.59

- Fixed downloaded-track skipping never starting in Spotify 1.3.x by reusing the already verified PlayerAPI from the native metadata collector's cached service-registry traversal.
- Kept PlayerAPI discovery active independently of optional metadata enrichment and logged the actual player source at queue startup.
- Added an integration regression from cached Map-held PlayerAPI to the original `queue_update` listener and `removeFromQueue` with a confirmed on-disk DONE result.
- Preserved RC57's working file-based checks and RC58's original queue-skip algorithm, 1x/50x listening/capture, and MP3 output.


## 3.0.0-rc.58

- Fixed React Fiber PlayerAPI search getting trapped in first-child/parent cycles and never traversing sibling branches on modern Spotify.
- Matched original Soggfy's persistent Platform polling, with retry when getPlayerAPI is temporarily unavailable instead of permanently disabling queue skipping after ~10 seconds.
- Added `classic queue platform pending` and `classic queue player ready` diagnostics, plus a Node regression test for sibling discovery, startup after 200 attempts and queue listener attachment.
- Preserved RC57's verified 2,214-file disk index/checkmarks, RC56 queue skipping logic, original no-status-database behaviour and all playback/capture controls.


## 3.0.0-rc.57

- Fixed a suspected silent MinGW/Windows filesystem enumeration problem by indexing saved audio files using native Unicode `FindFirstFileW`/`FindNextFileW`, preserving original Soggfy read-only file-based status detection.
- Added bounded `classic disk index` and `classic disk match/miss` debug entries to distinguish inaccessible folders, missing files, and artist/title mismatches.
- Regressed the exact user library filenames `Shpongle - Empty Branes.mp3`, `Shpongle - The Magumba State.mp3` and `Oasis - Wonderwall.mp3` against the configured `{all_artist_names} - {track_name}.{ext}` template.
- Did not touch the skip queue, status UI, playback speed, MP3 output, or original no-database behaviour.


## 3.0.0-rc.56

- Restored original Soggfy's `queue_update → data.nextUp → on-disk status lookup → Player.removeFromQueue` sequence for downloaded songs, adapted to modern Spotify queue sources.
- Fixed RC55 reading the wrong `getQueue().queued` list and caching a queue as checked before native file lookup completed.
- Kept per-track URI cache only for successful status responses, protected retries after timeouts, and supported UID-aware duplicate entries and queues over 128 items.
- Preserved original filesystem-derived green checks, 1× normal listening with downloads off, and the existing status UI/decoder/recovery code.


## 3.0.0-rc.55

- Removed the RC54 `SoggfyTrackStatus.tsv` status journal and all related persistence code; no new database is created or read.
- Restored original Soggfy behaviour: downloaded checks come from saved audio files; downloading/errors are live-session statuses only.
- Retained folder/file matching for the original Soggfy nested layout and older flat MP3s even when the current filename template changes.
- Preserved RC54's original-style 1× listening mode when downloads are off, and the saved 50× setting when downloads are turned back on.
- Preserved RC51 indicators, RC52 stall recovery, RC53 passive diagnostics and MP3 conversion.


## 3.0.0-rc.54

- Persisted terminal DONE/ERROR playlist statuses in a checksummed per-download-directory journal, restoring icons and failure reasons after Spotify restarts while verifying the completed file still exists.
- Recognized the original Soggfy nested Artist/Album/Track filename layout as well as flat legacy MP3s regardless of the current output template.
- Matched original Soggfy: downloads disabled plays at 1x even with the stored 50x preference, enabling downloads resumes the configured speed.
- Kept RC53 diagnostic hook, RC52 recovery, RC51 icon placement and native/MP3 audio handling intact.


## 3.0.0-rc.53

- Added passive lock-free entry/return, input and PCM counters to the existing Spotify x64 decoder hook (DebugLog only).
- Logged decoder and independent Ogg capture deltas every ~2 seconds on the existing history worker, with observational classifications for stalls.
- Added probe classification tests; kept RC52 50× decoder behavior, recovery watchdog, MP3 exports and RC51 status UI unchanged.


## 3.0.0-rc.52

- Fixed accelerated playback watchdog failing to arm on Spotify's native `track.uri`, `is_paused` and `is_playing` state fields.
- Retained camelCase playback-state compatibility and added a guarded transport-button fallback for missing play flags.
- Updated the current-track retry helper to support native Spotify URI and queue state; added a fallback Next action.
- Added watchdog initialization and rate-limited inactive-state diagnostics plus native-state recovery regression tests.
- Left RC51 status indicators, 50x PCM decoder, MP3 capture, SpotX and output settings untouched.


## 3.0.0-rc.51

- Fixed track badges binding to the first song because React Fiber scanning returned another row's URI.
- Added row-specific React menu extraction, safe local track-query identities, and support for multiple occurrences of a song.
- Fixed playlist title being misused as track album, preventing live state DONE/ERROR updates.
- Added multi-row status regression tests and rate-limited debug status response diagnostics.
- Preserved upstream icon styling and RC49 playback recovery.


## 3.0.0-rc.50

- Fixed RC48/49 red crosses appearing on home-page tiles, playlist covers and sidebar because generic ARIA rows were treated as tracks.
- Restored upstream Soggfy behaviour: only actual track-list rows with real track URIs receive indicators; missing files show no error cross.
- Insert badges only into the verified track's trailing duration cell and restore the original compact styling.
- Added DOM-scoping regression tests while preserving RC49 stalled-playback recovery and RC47 downloads.


## 3.0.0-rc.49

- Added conservative high-speed playback recovery after the track exceeds its expected accelerated wall-clock duration plus buffering allowance.
- Retry a stalled track twice before a single fallback skip; never act during deliberate pauses or at 1x.
- Log recovery actions and add tests preventing repeated skip or unwanted normal-transition resets.
- Kept RC47's completed-capture timeline fix and RC48's status icons unchanged.


## 3.0.0-rc.48

- Restored a red cross for tracks missing from the download folder and retained green checkmarks for completed downloads.
- Periodically refresh playlist indicators after conversion finishes, including when Spotify does not rebuild the row DOM.
- Stabilized icon positioning beside track durations and improved playlist row title parsing.
- Added a Classic UI status indicator regression test.


## 3.0.0-rc.47

- Fixed RC46 dropping otherwise complete downloads because Spotify's 1× SMTC timestamp refresh made an accelerated 50× media-position estimate jump backwards.
- Introduced a per-track monotonic accelerated clock to keep complete-listen validation stable across timestamp refresh, pauses, speed changes and natural next-track transitions.
- Kept the working RC46 PCM decoder hook and 1× playback behavior unchanged.
- Added regression coverage for a 50× audio timeline refresh and accepted natural completion.


## 3.0.0-rc.46

- Replaced the Spotify 1.3.1.234 per-track constructor speed hook with original-Soggfy-style PCM thinning at the live snd-decoder dispatcher.
- Reverse-engineered and validated the 1.3.1.234 x64 decoder layout: snd-decoder name RVA 0x01AA55A8, vtable RVA 0x01AA55B8, DecodeAudio slot RVA 0x01AA55C0, dispatcher RVA 0x00E9B3A0.
- Playback speed is now applied on every decode call after Spotify consumes the compressed input, so natural queue advances and pre-created next-track players no longer fall back to real 1x.
- Removed RC41's automatic track recreation/watchdog, which the RC45 diagnostic log proved caused a position rewind and could pause the naturally-advanced track.
- Speed changes are immediate on the PCM backend and no longer require queue manipulation or a track restart.
- Restored original Soggfy-style playback_stuck recovery: only an actual Spotify playback_stuck error triggers a current-track rebuild.
- Running Install.ps1 directly from Explorer now pauses at success or failure so the final output remains readable; terminal launches still return immediately.

## 3.0.0-rc.45

- Fixed the installer incorrectly reporting SpotX success after upstream SpotX stopped with an error but returned process exit code 0.
- Added preflight validation for Apps/xpui.spa and automatic restore from a valid Apps/xpui.bak when available.
- Added temporary backups of Spotify.exe, Spotify.dll, chrome_elf.dll and Apps/xpui.spa around the SpotX patch step, with automatic rollback on any detected SpotX failure.
- Added post-SpotX validation that xpui.spa is still a readable archive and contains SpotX's expected xpui.js patch marker.
- The default %APPDATA%/Spotify install is no longer passed to SpotX as a custom -SpotifyPath, preserving SpotX's normal repair/update behavior.
- SpotX is now invoked with podcasts_on so Soggfy only asks it to handle ads and update blocking, without the extra homepage podcast removal.
- Fixed stale installer text that still said RC40 baseline.

## 3.0.0-rc.44

- Fixed RC43 opening only a blank Spotify shell by removing the CEF-load gate from Spotify.dll hook startup.
- Spotify.dll hooks are now released by a direct loader-readiness check instead: several normal imports must already contain executable resolved targets, followed by a 1500 ms quiet grace period.
- This preserves the startup-crash protection without delaying the connectivity compatibility hook until after Spotify has already made its first network-state decision.
- RC42's unresolved delay-IAT guard and startup-disarmed acceleration remain in place.
- RC41 natural-transition speed recovery and RC40 Classic UI fallback remain unchanged.

## 3.0.0-rc.43

- Fixed the remaining instant startup crash on Spotify 1.3.1.234 by moving every Spotify.dll patch out of the DLL loader phase.
- New crash dumps showed the same execute-access violation at raw address 0x01F10B54 with process uptime under one second, proving the failure happens during Spotify.dll initialization before the UI/player paths run.
- Soggfy now waits until libcef.dll has loaded before touching Spotify.dll. CEF loading is used as the post-loader readiness signal because Windows cannot complete that later DLL load while Spotify.dll is still executing its loader initialization under the loader lock.
- Connectivity IAT repair, native playback-speed hook installation, and audio capture hook setup now all run only after that post-loader point.
- RC42's startup-disarmed acceleration, RC41's natural-transition speed recovery, and RC40's Classic UI fallback remain intact.

## 3.0.0-rc.42

- Fixed Spotify failing to launch when a persisted accelerated playback speed such as 50x was already configured at process startup.
- The native speed hook now installs in a safe disarmed state and passes Spotify's own native speed until the live player/UI explicitly arms acceleration.
- UI-requested speed changes and RC41 natural-transition recovery arm acceleration immediately before rebuilding the real current track.
- Hardened the Spotify connectivity compatibility hook so an unresolved delay-IAT entry is never overwritten; Soggfy now waits for Windows to resolve that import before patching it.
- This addresses the repeated startup crash signature that attempted to execute a low raw Spotify RVA before the normal Soggfy initialization logs completed.

## 3.0.0-rc.41

- Fixed accelerated playback dropping back to real 1x after Spotify naturally advances to the next track.
- Spotify 1.3.1.234 can reuse a pre-created next-track player on natural transitions, bypassing the constructor path where Soggfy applies the configured speed.
- Soggfy now recreates each newly-current track once when accelerated playback is enabled so the validated native speed hook is applied consistently.
- Added a URI guard and short retry/watchdog path so Soggfy's own recreation cannot loop and natural transitions are handled even when Spotify does not emit the same update event as a manual Next click.
- Manual Next remains supported and the configured speed persists across the queue.

## 3.0.0-rc.40

- Fixed the Classic Soggfy UI intermittently missing during normal Spotify 1.3.1.234 startup even though the native backend loaded successfully.
- Kept the existing CEF browser-creation callbacks and added post-start discovery of an already-created browser when no valid main frame was captured.
- Added validated browser, host, client and frame access in the fallback path.
- Uses the corrected CEF 151 BrowserHost get_client method slot identified during the earlier crash investigation.
- The fallback starts after a short grace period and retries on later CEF UI polls until a valid browser is found.
- Spotify 1.3.1.234 playback speed, capture, metadata, and installer behavior are otherwise unchanged.

## 3.0.0-rc.39

- Removed Soggfy's own ad-request blocking; the native CEF filter now blocks telemetry only.
- The native `Block Telemetry` option now targets only the Gabo and Dodo receiver-service endpoints.
- Ad paths such as `/ads/` and `/ad-logic/` are deliberately left to SpotX.
- Spotify client-update traffic remains untouched by Soggfy and is delegated to SpotX as well.
- The installer now offers SpotX by default, matching the original Soggfy workflow.
- SpotX is launched against the pinned Spotify 1.3.1.234.g59d6bf59 baseline with normal ad blocking and `-block_update_on`.
- Added `-SkipSpotX` for users who explicitly do not want SpotX and retained `-RunSpotX` for unattended installs.
- The installer validates Spotify 1.3.1.234 before patching so SpotX is not accidentally applied to the wrong client build.
- SpotX runs before Soggfy is copied into the Spotify directory, matching the safer original install order.
- RC38's clean Spotify 1.3.1.234 runtime rollback is otherwise unchanged.

## 3.0.0-rc.38

- Reverted the active runtime to the last known-good Spotify 1.3.1.234 codebase from RC14.
- Removed the Spotify 1.3.3.264 playback-speed experiments introduced after RC14, including ContextPlayer/SessionTrackPlayer probing, PCM helper hooks and the later DecodeAudioData-equivalent backend.
- Removed the RC29 accelerated-EOS completion override and RC31-RC37 scrubber, next-track, CEF startup-race and delayed-hook experiments.
- Restored the original validated 1-50x Spotify 1.3.1.234 track-player constructor hook unchanged.
- Restored the RC14 CEF metadata/UI, telemetry filter, native To Disk fallback and normal Spotify.dll startup behavior.
- Restored RC14 complete-listen validation and playback-rate-aware timing without the later 1.3.3-specific completion workarounds.
- Spotify 1.3.1.234 is the intended test baseline for this release. Other Spotify builds fail closed for native playback speed.
- This release is deliberately a clean rollback rather than a hybrid of RC14 and the later 1.3.3 experiments.

## 3.0.0-rc.14

- Fixed Spotify 1.3.3.264 crashing during startup when Soggfy's native playback-speed hook was installed.
- Crash-dump analysis showed repeatable execute access violations at a raw low Spotify RVA before the UI loaded, while the upstream Floggfy startup path remained stable.
- Playback-speed injection now fails closed by Spotify file version instead of trusting the pattern match alone.
- The native 1-50x speed hook remains enabled only on the runtime-validated Spotify 1.3.1.234 ABI for now.
- Spotify 1.3.3.264 and other unvalidated builds run at normal 1x speed, leaving capture, Classic UI, metadata and conversion functionality available.
- The Classic settings slider now displays effective 1x and is disabled when the native speed hook is unavailable.
- Added regression coverage for the playback-speed compatibility policy.

## 3.0.0-rc.13

- Expanded Soggfy.log so normal logging records enough state to diagnose capture failures without requiring a debug build.
- Logs capture configuration changes including configured/effective playback speed, speed-hook availability, codec toggles, output preset, FFmpeg path and save root.
- Logs Ogg BOS/EOS details, page sequence/serial/granule state on rejection, compressed byte/page counts and capture-vs-media duration.
- Logs raw Windows media position separately from Soggfy's extrapolated position, timeline snapshot age, playing state and playback rate.
- Incomplete-listen failures now state the exact reason: start too late, media-clock discontinuity, rewind, position ahead of expected progress or duration change.
- Logs full-listen completion, stream association candidates, publication destination, native/output format and post-processing result.
- Debug Log additionally records every sampled media timeline and replayed Ogg-page details.
- Added regression coverage for the new listen rejection diagnostics.

## 3.0.0-rc.12

- Changed GitHub Releases to publish one all-in-one Windows x64 ZIP instead of multiple build assets.
- The root of the ZIP contains automatic `version.dll` mode, settings, scripts, build information, checksums and documentation.
- Optional launcher mode now lives under `Launcher/` in the same ZIP.
- Release CI verifies that both automatic and launcher payloads are present in the single archive.
- GitHub's automatically generated source-code ZIP and tarball remain visible separately.

## 3.0.0-rc.11

- Synced selected upstream improvements through Mainkill1/Floggfy v1.1.0.
- Added Floggfy 1.1.0's optional explicit launcher as a separate `Soggfy.exe` + `Soggfy.dll` startup mode while keeping normal `version.dll` automatic mode unchanged.
- Launcher mode stops running Spotify processes from the same installation, starts a fresh process, explicitly loads the adjacent DLL before application startup and waits for Soggfy readiness.
- Kept automatic and launcher packages separate so the two injection modes cannot accidentally be installed together.
- Ported upstream episode current-item handling so sparse episode titles remain visible even when music artist/album fields are absent.
- Episode playback quality identity now uses the Spotify episode URI, preventing same-title episodes from borrowing stale decoder details.
- Retained Soggfy's newer Ogg replay tolerance, accelerated complete-listen validation, Classic UI, legacy-library matching and post-processing instead of rebasing onto the older upstream capture core.
- Updated release packaging, checksums, CI verification, README and upstream tracking for the new launcher artifact.

## 3.0.0-rc.10

- Fixed complete-listen validation incorrectly assuming 1x playback while Soggfy's native speed control was running Spotify faster.
- Media-session position extrapolation now advances using the active Soggfy playback rate when the validated speed hook is available.
- Listen start-time, expected-position, natural-end and delayed-title calculations are now playback-rate aware.
- High-speed polling tolerances scale with playback rate so normal 10x-50x progress is not mistaken for a seek.
- Real seeks/skips still invalidate the listen, and publication still requires a complete validated Ogg/FLAC stream.
- Added regression coverage for 50x playback, natural transitions, delayed title updates and real forward seeks.

## 3.0.0-rc.9

- Fixed valid Ogg captures being discarded when Spotify internally replays already-consumed Ogg pages during buffering/decoder reuse.
- Replayed pages from the same logical stream are ignored instead of being appended twice or treated as a missing-page failure.
- Replayed Vorbis BOS/identification pages no longer replace an in-progress capture.
- Genuine forward page gaps, CRC failures, serial mismatches, corrupt granules, seeks and incomplete listens are still rejected.
- Added regression coverage proving a capture can survive duplicate data and BOS pages and still complete normally.

## 3.0.0-rc.8

- Made Skip Downloaded Tracks recognize existing Soggfy audio regardless of the currently selected output format.
- Added conservative legacy flat-library detection for exact `Artist - Track.ext` and `All Artists - Track.ext` filenames.
- Legacy matching supports MP3, M4A/MP4, Ogg, Opus, FLAC, AAC and WAV files.
- Preserved old Soggfy filename escaping modes and the historical all-artists slash-to-comma behavior.
- Legacy matches are combined with normal template matches and only count as downloaded when exactly one file matches, avoiding ambiguous skips.
- Added regression coverage based on flat MP3 libraries, multi-artist files, AC/DC escaping and format changes.

## 3.0.0-rc.7

- Fixed the Classic Soggfy settings/sliders button not opening reliably in Spotify's live top bar.
- Stopped borrowing Spotify's navigation-button CSS class for injected Soggfy controls.
- Made the Downloads and Settings controls explicit standalone `type="button"` elements with isolated click handling.
- Kept the retractable top-bar layout stable while expanding to expose the settings button.
- Mounted the settings overlay directly instead of through an unstyled wrapper and raised it above Spotify UI layers.
- Added modal focus and Escape-to-close handling.

## 3.0.0-rc.6

- Ported the full old Soggfy-style UI workflow onto the modern x64 backend.
- Restored per-track IN_PROGRESS, CONVERTING, DONE, ERROR, WARN and IGNORED status indicators.
- Restored Skip Downloaded Tracks and Skip Ignored Tracks.
- Fixed upstream issue #150 by using the same canonical path escaping for file creation and downloaded-track lookup; AC/DC and Gary Numan / Tubeway Army are covered by regression tests.
- Restored resource-aware Ignore / Unignore behavior for tracks, episodes, albums, playlists and artists.
- Restored Generate M3U using the real downloaded-file status backend.
- Restored integrated MP3, M4A/AAC, Opus and custom FFmpeg output presets after validated native capture.
- Added automatic native-AAC fallback for old FDK AAC presets when libfdk_aac is unavailable.
- Restored cover-art embedding/saving and lyrics embedding/saving; synchronized lyrics use .lrc and plain lyrics use .txt.
- Restored Canvas saving with bounded native downloads and atomic publication.
- Restored the Block telemetry toggle with a scoped CEF request filter.
- Restored separate podcast/episode metadata and Podcast template handling.
- Restored the 1–50x playback-speed setting using a validated modern x64 Spotify.dll track-player hook that fails closed on unsupported layouts.
- Preserved Floggfy RC5's current Song / Quality / Format / Sample-rate readout inside Classic settings.
- Added a bounded shared downloaded-file index cache so status ticks and Skip Downloaded do not rescan the output tree for every UI mutation.
- Retained the Floggfy RC5-derived native Ogg/FLAC engine, cached metadata, dynamic hook discovery, diagnostics and hardened release pipeline.

## 3.0.0-rc.5

- Replaced the Floggfy-style To Disk menu as the default interface with a modern reimplementation of old Soggfy's Spotify integration.
- Added the old-style top-bar Downloads toggle and Soggfy settings button/modal.
- Wired Classic UI controls directly to the modern x64 capture settings: Downloads, Ogg, FLAC, save location, path templates, artist normalization, metadata and logging.
- Kept the native To Disk menu as an opt-in fallback only (`Classic UI=0`, `Native Menu=1`).
- Kept the CEF bridge alive when metadata is disabled so the Soggfy UI itself still works.
- Added JavaScript syntax validation for the injected Classic UI.
- Did not restore the obsolete localhost WebSocket server, x86 hooks, playback-speed downloader or other legacy transport code.

## 3.0.0-rc.4

- Hardened the release build without changing the RC5-derived capture runtime.
- Moved release DLL production to a newer Windows/MSYS2 MinGW64 path with GCC 14+ and binutils 2.44+ minimum checks.
- Added Windows VERSIONINFO metadata generated from the repository VERSION file.
- Added exact build-toolchain recording in BUILDINFO.txt.
- Added raw DLL release assets and external SHA-256 coverage for both the DLL and final ZIP.
- Added CI verification for the version resource, MSVCRT target and release checksum manifest.

## 3.0.0-rc.3

- Synced the active x64 engine through Floggfy v1.1.0-rc.5.
- Fixed the To Disk footer sometimes showing no song or the previous song.
- Refreshes current-track state from Spotify's cached player state once per second without endpoint requests.
- Formats visible To Disk footer labels through CEF's public FormatLabel callback before display.
- Removed the bitrate footer row to match RC5's stricter current-track reporting.
- Keeps decoder details only when current track identity and quality agree; stale or conflicting state remains unavailable.
- Retains Soggfy path templates, cached metadata path enrichment, installer/uninstaller, diagnostics and post-processing on top of RC5.

## 3.0.0-rc.2

- Synced the active x64 engine through Floggfy v1.1.0-rc.4.
- Added read-only current playback information to **To Disk**: song, Spotify quality level, codec, average bitrate, sample rate and FLAC bit depth.
- Quality observation remains available with Downloads off and uses bounded decoder/header observation rather than full capture buffers.
- Added RC4's freshness, identity, ambiguity, replay/seek and codec-conflict protections for quality reporting.
- Added the RC4 Linux and Windows playback-quality regression tests.
- Kept Soggfy's custom path templates and cached-metadata path enrichment on top of the RC4 engine.
- Restored the old Soggfy `{release_date}` path token using identity-checked cached metadata.
- Store optional AAC conversions in an M4A container so metadata and artwork have a proper container.

## 3.0.0-rc.1

- Rebased the active implementation on Floggfy v1.1.0-rc.3 instead of the obsolete x86 Soggfy hooks.
- Added native Ogg and FLAC capture with complete-listen validation, atomic publication and quality-aware replacement.
- Added dynamic Spotify audio-hook discovery and import-name based connectivity repair.
- Added local/cache-only rich metadata enrichment.
- Added Soggfy-style configurable path templates.
- Added cached album-artist, contributing-artist, disc and release-year values to template rendering.
- Added conservative path-only artist separator normalization that leaves names such as AC/DC intact.
- Added PowerShell install/uninstall scripts with backup/restore handling.
- Added optional FFmpeg post-processing outside the injected capture DLL.
- Added Linux regression tests, MinGW x64 build CI and deterministic release packaging.
- Preserved the previous x86 code under legacy/.
