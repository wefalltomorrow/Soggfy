# Soggfy

A maintained Windows x64 continuation of Soggfy with the old Soggfy Spotify UI and selectively ported Floggfy behavior.

**Engineering status (December 7, 2026):** Runtime head 718a0570467a1980f62b9a0751dd25988659b91e passed all four jobs in [CI run #380](https://github.com/wefalltomorrow/Soggfy/actions/runs/47745083287): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. Independent verification passed for Actions artifact 16028491344 (3,388,923 bytes; SHA-256 fbdbc1aa7e7ce551dcb60a6f810c2449fe42bbbaebe1aaf13b9aa3b98d7c5855) and the 35-member RC88 package (3,391,285 bytes; SHA-256 6f49f027937d67adf07e55d8629174dc454437c43fc4bba368c58c93445e6f39). The package, installed DLL, and module loaded by all seven Spotify processes match at SHA-256 d3c820158a7f817a8785c40d1d739ce168394454537b67ca66d425b50ec11c0c. The tested client is Spotify Windows x64 1.3.1.234. Documentation-only PR head 270a6a4b3ae9caa68e2c75d31cd03831fa0f8484 passed all four jobs in [CI run #381](https://github.com/wefalltomorrow/Soggfy/actions/runs/47753268900). Independent verification passed for artifact 16031522598 (3,390,155 bytes; SHA-256 b80540e31cc5858d3c627172c7e1057702eed4dc18622bea0d09ff0f1571f9a7) and its 35-member RC88 package (3,392,547 bytes; SHA-256 906771aaabefd5c2f39d724d52c98e7c65a4ef7d0a978ca691d196baa277068). Both packaged DLLs, the installed DLL, and the module loaded by all seven running Spotify processes match at SHA-256 d3c820158a7f817a8785c40d1d739ce168394454537b67ca66d425b50ec11c0c. CI and package checks do not close the live ownership, transition, shutdown, skip, or recovery gates.

**Live acceptance status (December 7, 2026, 05:15 UTC):** Twelve tracks now have complete-capture, listen_complete, and successful-publication records. The seven earlier tracks are followed by Lynyrd Skynyrd — “Simple Man,” Alex K — “If You Were Mine,” CIRRUS — “Back On A Mission,” Beyoncé — “Sweet Dreams,” and 3 Doors Down — “Kryptonite.” FFprobe confirms all five newer files are MP3, 44.1 kHz stereo, 320 kbps, with durations matching the completed media timeline; their byte counts and SHA-256 digests are recorded in [MILESTONES.md](MILESTONES.md). Several capture Ogg BOS/EOS records still use different context IDs, so repeated completed files do not establish playback-instance ownership. An earlier accessibility snapshot lagged the visible player during a track change; a later refreshed view showed “Another Brick in the Wall, Pt. 2” consistently. Treat UI snapshots as time-sensitive evidence, not as the capture identity oracle.

The malformed “Disarm You” stream was rejected when Ogg sequence 16 followed expected sequence 3 (three pages, 5,917 bytes); no partial output was accepted. Previously accepted checks include the Classic Generate M3U save-dialog export (25 local entries), downloaded-track skip for one exact Spotify recording, and decoder smoke checks after a track change and restart. Ownership through ad/DJ/interstitial transitions, callback completion and synchronized teardown across race/cancel/failure paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery remain open. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending adequate ownership and lifecycle evidence. PR #64 remains open and unmerged; merge and official release remain separate gates. See [MILESTONES.md](MILESTONES.md) for the full evidence ledger.

The current playback-speed target is Spotify Windows x64 1.3.1.234.g59d6bf59. Exact 1.3.10.2586 static capture patterns pass the independent Python audit, but playback-speed discovery and pinned decoder checks fail; the production scanner has not been run on 1.3.10, and runtime behavior remains unverified, so 1.3.10 remains unsupported and disabled. Exact 1.3.11.2657 and 1.3.12.2778 DLLs fail Soggfy's current capture and speed checks. See [SPOTIFY_COMPATIBILITY.md](SPOTIFY_COMPATIBILITY.md) and [FLOGGFY_20261130_REVIEW.md](FLOGGFY_20261130_REVIEW.md).

Run #381 is the latest verified CI/package candidate, and its DLL matches the installed runtime at head 718a0570467a1980f62b9a0751dd25988659b91e. It is not an official release.

## What it does

**Spotify compatibility:** Playback speed and statically validated capture signatures are pinned to Windows x64 Spotify 1.3.1.234.g59d6bf59; live capture ownership and lifecycle still need runtime evidence. Spotify 1.3.10.2586 has a signed exact-DLL static audit with passing capture-pattern/layout checks, but speed and pinned decoder checks fail and the client remains unsupported pending direct scanner and runtime validation. Exact 1.3.11.2657 and 1.3.12.2778 DLLs fail Soggfy's capture-signature and speed checks and remain unsupported. Floggfy's checks do not establish Soggfy compatibility. See [SPOTIFY_COMPATIBILITY.md](SPOTIFY_COMPATIBILITY.md) and the [November 30 Floggfy review](FLOGGFY_20261130_REVIEW.md).

- Uses the old Soggfy-style top-bar Downloads button and Soggfy settings modal.
- Shows per-track status icons for downloading, converting, completed, failed, warning and ignored states.
- Restores Skip Downloaded Tracks, Skip Ignored Tracks, Ignore/Unignore and Generate M3U.
- Offers a conservative 1–30x playback-speed control only on explicitly runtime-validated Spotify player ABIs. Unsupported or newer builds fail closed at 1x instead of risking startup.
- Restores old-style output presets including MP3, M4A/AAC, Opus and custom FFmpeg output.
- Captures Spotify's native Ogg or FLAC data and keeps native FLAC lossless. Direct native podcast MP3 capture remains disabled pending stronger playback-identity and lifetime evidence.
- Embeds artwork, lyrics and rich locally cached metadata when enabled.
- Can save cover art, synchronized lyrics as .lrc, plain lyrics as .txt, and Spotify Canvas video.
- Uses separate track and podcast path templates.
- Refuses incomplete, skipped, seeked or broken captures instead of publishing partial files.
- Skips equal or better existing files and protects quality upgrades with identity checks and destination locks.
- Uses dynamic x64 hook discovery instead of fixed Spotify offsets.
- Keeps capture, UI, metadata and playback-speed integrations independent. Soggfy handles telemetry privacy filtering; SpotX handles ads and Spotify update blocking.
- Preserves Floggfy RC5's current Song / Quality / Format / Sample-rate information inside the Classic settings UI.
- Uses a bounded, short-lived file index for downloaded-track ticks/Skip Downloaded instead of recursively rescanning the library on every UI mutation.
- Recognizes legacy Soggfy libraries, including flat `Artist - Track` / `All Artists - Track` files and existing audio in a different output format.
- Keeps Floggfy's native To Disk menu only as an optional troubleshooting fallback.

RC88 packages a build-bound validation helper beside each DLL. The installer
uses a filename containing its build hash and retains older helpers for rollback.
Uninstall retains the matching helper when restoring a DLL backup. Saved-recording
metadata rewriting remains disabled pending the preservation and coordination
work described in METADATA_REFRESH_DESIGN.md. Keep the extracted package complete.

RC75 adds installation-directory rollback, bounded event-driven manual watch
conversion and native playlist save acknowledgements. Failed rollback retains
recovery files; only confirmed publication reports Saved. See RELEASE_NOTES.md
for scope and MILESTONES.md for remaining work.

RC74 adds cached playback IDs, pause/buffering checks and capture fences around
observed unsupported, remote or stale playback. The heartbeat runs with metadata
enrichment off. Exact decoder-to-playback binding and live acceptance remain open;
one-second polling does not guarantee all ads are isolated. See RELEASE_NOTES.md.

RC73 isolates decoder events across settings changes and queue loss, carries
scoped decoder ownership through nested calls, and rejects known owner conflicts.
It does not yet establish Spotify playback-instance or advertisement identity.

RC72 adds track-identity duplicate routing and album URI tags. A verified different
track at the configured path routes to Duplicates with escalating ID suffixes;
legacy files keep their established paths. Classic recognizes tagged duplicates,
and native/manual conversion copies both container and audio-stream metadata.
Identity reads support Ogg, FLAC and MP3 ID3; unsupported or oversized metadata
does not authorize an identity-based upgrade. See RELEASE_NOTES.md for limits.

RC71 fixes buffer allocation recovery, checks launcher architecture before stopping
Spotify, and requires a matching package to verify DLL ownership before uninstall.
An unrelated DLL is retained even with -Force; use the package matching the installed
version. See [UPSTREAMS.md](UPSTREAMS.md) and [FLOGGFY_20261130_REVIEW.md](FLOGGFY_20261130_REVIEW.md) for the current Floggfy comparison and remaining compatibility gaps.
RC70 bounds manual conversion time, supervises converter child processes, and
protects conversion sources against concurrent writes and replacement at deletion.
It retains RC69 conversion/watch reliability, queue recovery and complete M3U export.
It also retains the RC68 large-library lookup and paged visible-track improvements.
Incomplete library scans show a warning. Conversion retries can reuse a validated
retained Ogg/FLAC file while preserving it; retries occur when a capture reaches
publication, so Skip Downloaded may need to be disabled for a replay. The manual
PostProcess script validates output before deleting an original and uses MP3
320 kbps. See RELEASE_NOTES.md and VALIDATION.md for candidate test results and
the remaining live Spotify validation requirement.

## Install

**The published RC61 package targets Spotify Windows x64 1.3.1.234.g59d6bf59.** That is the only supported target for Soggfy's native 1–30x playback-speed hook; saved speeds above 30x are limited to 30x, and other versions fail closed. Static audits of exact 1.3.11.2657 and 1.3.12.2778 client DLLs found none of Soggfy's six capture signatures; the speed checks also fail. Floggfy v1.4.2's startup/hook checks do not establish Soggfy compatibility. See the [compatibility matrix](SPOTIFY_COMPATIBILITY.md) before trying another client. Microsoft Store installs remain unvalidated. RC88 is a verified CI candidate, not an official release; use the [Releases page](https://github.com/wefalltomorrow/Soggfy/releases) for published packages.

Releases use a single all-in-one Windows x64 ZIP. It contains both startup modes; install **only one**.

**Automatic mode** is the normal choice:

1. Install Spotify Windows x64 **1.3.1.234.g59d6bf59** and quit Spotify.
2. Download `Soggfy-v*-Windows-x64.zip` from Releases and extract it.
3. Run `Scripts\Install.ps1`.
4. Accept the default SpotX prompt to enable SpotX ad blocking and Spotify update blocking.
5. Start Spotify normally.

The installer validates the pinned Spotify version, runs official SpotX first with `-block_update_on`, then installs Soggfy. It backs up a pre-existing `version.dll` instead of silently overwriting it. Use `-RunSpotX` to force SpotX for unattended installs or `-SkipSpotX` to explicitly skip it. `Scripts\Uninstall.ps1` removes Soggfy/restores its `version.dll` backup but does not uninstall SpotX.

Manual copying of `version.dll` still works, but manual installs do not automatically gain SpotX's ad/update blocking.

**Launcher mode** is an optional fallback when Windows/Spotify skips the adjacent `version.dll`:

1. Quit Spotify and remove Soggfy's automatic `version.dll` from the Spotify folder.
2. From the same ZIP, copy `Launcher\Soggfy.exe`, `Launcher\Soggfy.dll` and `Launcher\SpotifyHistory.ini` beside `Spotify.exe`.
3. Start `Soggfy.exe`. It stops Spotify processes from that same installation, starts a fresh Spotify process and explicitly loads the adjacent `Soggfy.dll`.

After either startup mode, use the Soggfy Downloads button in Spotify's top bar, open settings with the sliders button, and play a track from start to finish without seeking or skipping.

## Classic Soggfy UI

The default interface follows the old Sprinkles workflow rather than Floggfy's To Disk menu.

The settings modal includes playback speed, output format, Skip Downloaded, Skip Ignored, cover-art and lyrics options, Canvas saving, Base/Track/Podcast/Canvas paths, invalid-character replacement, Block telemetry, Move Add to Queue to top, native FLAC/Ogg controls, cached metadata, logging, diagnostics and whether to retain the native original after conversion. The Block telemetry toggle is privacy-only; ad/update blocking belongs to SpotX.

Track rows use the old status model:

- downloading / in progress
- converting
- completed
- failed
- warning
- ignored

Completed tracks can be opened in Explorer from the status indicator.

The context menu restores Ignore / Unignore and Generate M3U. Ignore rules can apply to track, episode, album, playlist or artist resource URIs, and Skip Ignored respects them.

## Output formats

Capture always starts from Spotify's native compressed Ogg or FLAC data. Optional FFmpeg conversion happens only after the complete native file has been validated and published.

MP3 presets convert a validated native Ogg/FLAC capture. They do not enable direct capture of Spotify's native podcast MP3 stream; that feature remains disabled until decoder association, recording completeness and native lifetime are established.

Built-in presets include:

- Original OGG / FLAC
- MP3 320K
- MP3 256K
- MP3 192K
- M4A 256K (FDK AAC)
- M4A 224K VBR (FDK AAC)
- M4A 160K (FDK AAC)
- Opus 160K
- Custom FFmpeg arguments

If an FFmpeg build does not include libfdk_aac, the old FDK-labelled M4A presets automatically fall back to FFmpeg's native AAC encoder instead of simply failing.

By default the validated native Ogg/FLAC is retained after conversion. Scripts\PostProcess.ps1 is also included for manual/batch conversion workflows.

The manual converter supports Windows PowerShell 5.1 and PowerShell 7. Keep
Scripts/ConverterProcess.cs beside PostProcess.ps1. FFmpegPath accepts an .exe or
.ps1 wrapper. Successful converters and wrappers must leave stderr empty;
informational wrapper output can use stdout. FFmpeg runs at error log level,
and any stderr byte rejects that attempt even if its exit code is zero. Encoding
and full output validation share one deadline: by default,
five minutes plus one second per 64 KiB of source data, capped at six hours.
Use -TimeoutSeconds 900 to choose a 15-minute budget per file. A timed-out file is
retained; watch mode continues to other files and retries it with bounded backoff.
Stopping PowerShell terminates supervised converter descendants. Forcibly ending
PowerShell can leave a temporary output because script cleanup cannot then run.

## Output paths

Fresh installs use the original Soggfy-style track template:

    Path Template={artist_name}\{album_name}{multi_disc_path}\{track_num}. {track_name}.{ext}

Podcast episodes use the separate Podcast template.

Available tokens include artist_name, all_artist_names, album_name, track_name, track_num, track_num_2, disc_num, release_year, release_date, multi_disc_path, multi_disc_paren and ext.

Cached metadata is used for album artist, contributing artists, disc information and release date/year when it passes the same identity checks used for tagging.

### Slash-name fix / upstream issue #150

Downloaded-track lookup and file creation now use the same canonical path escaping rules.

That specifically fixes the old Skip Downloaded Tracks bug with artists such as AC/DC and Gary Numan / Tubeway Army.

The regression suite tests both cases directly, including converted MP3 lookup, so saving and downloaded-file detection cannot silently drift apart again.

### Existing / legacy Soggfy libraries

Skip Downloaded Tracks checks the configured path template first, but accepts any supported existing audio extension rather than only the currently selected output format. It also has a conservative fallback for old flat libraries named `Artist - Track.ext` or `All Artists - Track.ext`. The fallback requires an exact artist/title filename match; title-only files are not guessed. If multiple files match the same track, the UI reports a warning instead of treating the result as safely downloaded.

When enabled, Skip Downloaded Tracks removes recognized matches from Spotify's upcoming queue. It does not disable capture for a track that is already playing. To test a track already marked downloaded, temporarily turn this setting off or play a track that is not already in the library.

## Fallback UI

The Floggfy-style native To Disk menu is suppressed while Classic UI is enabled.

RC40 adds a post-start browser-discovery fallback so the Classic UI still appears if Spotify creates its main CEF browser before Soggfy observes the normal browser-creation callback.

For troubleshooting only, set Classic UI=0 and Native Menu=1 in the Soggfy section of SpotifyHistory.ini and restart Spotify.

If the injected UI is unavailable after a Spotify update, capture can still be enabled with Downloads=1 in SpotifyHistory.ini.

## Diagnostics

### Optional connectivity workaround

RC83 changes the legacy connectivity override from unconditional to explicit
opt-in. If Windows incorrectly reports no Internet and you rely on this workaround,
set NetworkPatch=1 under [To Disk] in SpotifyHistory.ini, then restart Spotify.
The default and missing-key behavior is off. Only the unquoted value 1 enables it;
duplicate keys, malformed/unreadable input and files larger than 64 KiB opt out.
This option is separate from Block telemetry and SpotX. It treats a usable adapter
address as Internet connectivity; it does not test actual Internet reachability.
Edits take effect at the next startup and survive unrelated Classic settings saves.

### Logging

Choose **Log detail** in Classic settings, or set **LogLevel** under **[To Disk]**:
0 disables logging; 1 records completions, warnings and failures; 2 adds activity;
4 adds diagnostics. Fresh installs default to 1. Existing INIs without LogLevel
retain their Log/DebugLog behavior (off=0, normal=2, debug=4). Explicit invalid
levels normalize to 1; exact values 0, 1, 2 and 4 are accepted.

Activity goes to Soggfy.log; diagnostic traces go to Soggfy-diagnostics.log
in the save root. Each has an independent 128-record queue and a 5 MiB file cap.
Producers do not wait for queue space. Overflow/lock-contention drops are reported
per lane; a diagnostic burst cannot consume activity queue slots. Both lanes use
one disk worker, so this does not isolate disk latency. Files reset at their cap.
Scripts/Diagnose.ps1 includes the last 80 lines from each file.

For a bounded raw-stream investigation, set `StreamDump=1` under `[To Disk]`
in `SpotifyHistory.ini` and restart. The default is off. Session payloads and
replay instructions are documented in [AUDIO-HISTORY.md](AUDIO-HISTORY.md).

## Safety / implementation notes

The current UI does not restore the old localhost WebSocket server or old x86 decoder hook.

Instead:

- UI controls communicate through the in-process CEF bridge.
- Native capture remains bounded and memory-only until a complete listen is validated.
- FFmpeg starts only after native publication.
- Canvas downloads are bounded and published from a temporary file only after completion.
- Soggfy's native request filter is telemetry-only: it blocks the Gabo and Dodo receiver-service endpoints. Ad/ad-logic paths and client-update traffic are deliberately left to SpotX.
- Playback speed uses a separately validated Spotify.dll player-construction hook and fails closed when the target cannot be uniquely identified.

## Build and test

Release builds use Windows/MSYS2 MinGW64 and include exact compiler/linker details in BUILDINFO.txt. See BUILDING.md.

A Debian/Ubuntu/WSL reference build is also supported:

    sudo apt install build-essential python3 nodejs mingw-w64
    bash test-native.sh
    bash build-native.sh
    python3 package-release.py

CI covers native capture, FLAC/Ogg tagging, cache metadata, path templates, issue #150 path matching, playback-speed target discovery, telemetry-only URL filtering, PowerShell/JavaScript syntax, Windows x64 compilation, PE metadata and release hashes.

## Project history

The previous 2024 x86 Soggfy source is preserved under legacy/ for reference.

The active x64 base is synced selectively through Mainkill1/Floggfy v1.1.0. See UPSTREAMS.md for the exact source revision and community work reviewed while building this fork.

## Credits

- Rafiuth/Soggfy — original project, UI model and CC0 source
- Mainkill1/Floggfy — modern x64 capture, FLAC, dynamic discovery, cache metadata and validation base
- SuperSecretEyeball/Soggfy-Fixed and MacKinnon7/Soggfy-Fixed — community fixes and build ideas
- SpotX-Official/SpotX — ad blocking and Spotify update blocking used by the installer
- AndyBogle1, coleaderme and MrSykenro — installer/TLS/SpotX fixes reviewed while modernizing the fork
- MinHook, libogg and CEF — see bundled third-party notices

The modern Floggfy-derived code remains under the MIT license in LICENSE. Original Soggfy CC0 terms are retained at native/vendor/soggfy/LICENSE.txt and under legacy/.

Not affiliated with Spotify.
