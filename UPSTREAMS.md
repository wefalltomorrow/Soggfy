## November 30, 2026 Floggfy v1.4.2 review

Floggfy v1.4.2, published November 29, is the newest release checked. Its
release notes report startup and hook attachment checks on Spotify
1.2.97.270, 1.3.10.2586, 1.3.11.2657 and 1.3.12.2778, with recorded-stream
replay used for the 1.2.97 audio check and partial helper-process update
coverage in launcher mode. The release also describes a unified Ogg/FLAC/AAC/MP3
capture hook, prefetch retention across track changes, and an AAC completion fix.
See [FLOGGFY_20261130_REVIEW.md](FLOGGFY_20261130_REVIEW.md) for the selective
port review and [SPOTIFY_COMPATIBILITY.md](SPOTIFY_COMPATIBILITY.md) for the
Soggfy per-build evidence boundary. These upstream checks do not validate
Soggfy's private hook ABI or playback identity. No unverified hook, update
blocker, or native MP3 publication was enabled.

## RC74 client playback boundaries — November 8, 2026

Continues the pinned v1.3-RC6 (7b825e3b942596c3e912fbbf7a0487abd7578e47)
review. Its cached PlayerAPI fields informed client-ID observation and unsupported
content fencing. The pinned Spotify binary lacks both instruction anchors used
by its private playback-ID hook; that hook and offsets were not copied.
This is not a fresh latest-release survey or full feature parity. Exact native
playback binding, native podcast MP3 capture and live acceptance remain open.

## RC73 decoder-event isolation — November 8, 2026

Continues the source review of Floggfy v1.3-RC6
(7b825e3b942596c3e912fbbf7a0487abd7578e47). RC73 uses Soggfy's existing
decoder hook to carry dynamic call context without adding private object offsets.
It fixes event-entry epoch races, rejects known decoder-owner conflicts, separates
codec context keys and fences queue loss. It does not port the upstream private
playback identity bridge or establish full upstream feature parity. Direct playback
identity/ad isolation, native podcast MP3 capture and live validation remain open.

# Upstream sources

JPEG validation uses libjpeg-turbo 3.2.1 commit
7b4993786d856cbccabfc0ed2f923ba000e326cc (libjpeg-turbo/libjpeg-turbo).
Selected decoder sources and templates are unmodified, with LICENSE.md,
README.ijg and exact SHA-256 manifests in native/vendor/libjpeg-turbo.
The test builder configures non-SIMD, non-arithmetic 64-bit GCC/Clang builds
without environment-selected memory limits; Soggfy supplies the system allocator.
RC87 links this dependency into the supervised helper, not the DLL. Generated JPEG fixtures
record their encoder, source pixels, options and hashes in tests/jpeg_fixtures.json.

Static-PNG validation additionally uses libpng 1.6.59,
commit cd952f49f95bb27154ae77dbb103032d95f6e580 (pnggroup/libpng), and zlib
1.3.2, commit da607da739fa6047df13e66a2af6b8bec7c2a498 (madler/zlib).
Selected source files are unmodified, with their upstream licenses and exact
SHA-256 manifests in native/vendor/libpng and native/vendor/zlib. These libraries
are linked into the RC87 helper, not the DLL. Source versions are
pinned for reproducible tests; this is not a claim of universal PNG compatibility.

The active x64 implementation started from:

- Mainkill1/Floggfy tag `v1.1.0`
- commit `dbf1ba819a7a7a52e9992ad5c786ac74b9a93cac`

The original Soggfy repository was at commit:

- Rafiuth/Soggfy `596bc4e3942a42f401e857c875ec456f9457b768`

The old source is preserved under `legacy/`.

Community work reviewed while building this fork:

- SuperSecretEyeball/Soggfy-Fixed — artist/path metadata changes and TypeScript cleanup
- MacKinnon7/Soggfy-Fixed — newer release-build workflow fixes
- AndyBogle1/Soggfy / upstream PR #143 — safer installer reuse behavior
- coleaderme/Soggfy / upstream PR #125 — TLS 1.2 installer compatibility
- MrSykenro/Soggfy / upstream PR #148 — current SpotX script URL
- upstream PR #102 — quoted/idempotent uninstall-path handling

Not every patch was copied literally. Fixes tied to the obsolete x86 installer/hook architecture were reimplemented only where they still apply to the modern x64 design.

Floggfy v1.1.0's optional explicit launcher and episode current-item identity fixes are included. The all-in-one ZIP includes the launcher in `Launcher/` alongside automatic `version.dll` mode. Use one mode at a time.

Soggfy's capture core intentionally remains ahead of Floggfy v1.1.0 in a few places: replayed Ogg pages are tolerated without duplicate writes, complete-listen validation is aware of accelerated playback, and the Classic UI/path/post-processing layers remain Soggfy-specific. A wholesale rebase would regress those fixes, so upstream changes are merged selectively.


## RC64 selective observer adaptation

Reviewed Mainkill1/Floggfy v1.2.4 (`cf72f18b65afc24ed3c5a4899c80d2ff68b75d74`)
and v1.2.5-RC1 (`15e4b764c7d78bd5ecfe67d6414def505a4410c5`). RC64 adapts
the dedicated media-reader and sequenced-snapshot boundary from commits
`4953c0a3874ec3178a6462183bb43739a22d132c` and
`72a4160c4cf6b26ae3fe759b76f673dd886af275`, with configuration revision fencing,
pre-artwork observation timestamps and Soggfy's existing accelerated clock.
The gated Windows test follows upstream's blocked-provider test approach.

Normal-speed timeline continuity rules, late-capture retention, repeat/delayed
identity handling and RC1's opt-in NetworkPatch defaults are not included in
that RC64 candidate. Later work is listed below; RC83 adds the NetworkPatch
opt-in policy. RC1 itself does not claim that random pauses are solved.

## Compatibility references

RC65 selectively adapts late-capture retention from Mainkill1/Floggfy commit
`f80dfdd91f740afdce22869308b504308e072a61`. Soggfy keeps its existing association
window and accelerated listen tracker, binds retention to the original completed
listen and defers selection while a retained competing stream is incomplete.
The shared portable policy is tested with actual Ogg and FLAC validators.
The RC64 exclusions above describe RC64 specifically; RC65 did not include
upstream repeat/delayed-identity generation changes. Network defaults remain
outside RC66 as well.

## RC66 selective repeat and identity adaptation

Adapted from Mainkill1/Floggfy commits
`1bb4bf303cf09b303cd3c585266479d7b100cb6d` (generation-aware repeats),
`54f4ff416ab4280e33ccc0db5a62c83bf6c8abef` (external coverage invalidation), and
`f27deafebf14f6929d34aee26da6f5e2367a57b7` (delayed title reconciliation).
Soggfy retains its 1x–30x clock and adds raw-reset evidence, previous-rate
continuity, immutable completion timing and generation-bound capture retention.
The one-second confirmation and original two-second identity window are tested
against normal and accelerated playback. This is a selective adaptation, not
feature parity or a wholesale upstream timeline replacement. Live Spotify
Repeat One behavior still needs validation.

Playback-speed compatibility was independently reimplemented against the current x64 Spotify track-player calling convention and validated with structural PE checks. Public reverse-engineering references were used only to confirm the modern calling convention and pattern family; no third-party implementation source was vendored.

The active hook requires a unique validated Spotify.dll target and fails closed when discovery is missing or ambiguous.

## November 5, 2026 comparison and RC71 selective ports

Compared RC70 (4327835b65c0e8005faaf38054ecb7ef6a7db0eb) with Floggfy
v1.3-RC6 (7b825e3b942596c3e912fbbf7a0487abd7578e47), published November 5,
2026 at 01:16:30 UTC. The release tag is ahead of main (6c7218475f33867a44f732dad89437508d73bfed).
Sources: https://github.com/Mainkill1/Floggfy/releases/tag/v1.3-RC6 and its tagged
source tree. Release notes describe a prerelease still awaiting an exact-artifact
restarted live walkthrough. Earlier upstream live checks used their own client and
do not validate Soggfy's pinned Spotify 1.3.1.234.g59d6bf59.

RC71 adapts compressed_buffer.cpp allocation ownership and spare-capacity arithmetic,
plus the allocation-failure regression approach. It preserves uninitialized block
allocation to avoid unnecessary zero filling. It also ports launcher_architecture.h
and invokes RequireX64 before StopExisting, with Soggfy names and local regression
fixtures. These are small independent safety changes, not a capture-core rebase.

| Upstream change | Soggfy status after RC71 | Follow-up |
| --- | --- | --- |
| Buffer allocation failure recovery | Adapted and fault-injection tested | Included |
| Launcher PE architecture preflight | Ported before process control | Included |
| Dedicated observer, late retention and repeat generations | Earlier selective RC64–66 adaptations | Preserve accelerated-clock behavior |
| Direct Spotify playback source and decoder ownership | Not ported | Integrate private ABI discovery, producer sequences and capture ownership together |
| Playback identity bridge and staged natural transitions | Not ported | Test bounded history, repeats, preloads, pause/resume, skips and seeks across 1x–30x |
| Ad/DJ/interstitial audio isolation | Not ported | Requires trustworthy playback and decoder identity; SpotX remains separate |
| Native podcast MP3 parser/capture | Not ported | Podcast path templates and MP3 transcoding are not native MP3 capture |
| Concurrent capture validation and lifecycle/cross-format refinements | Partial overlap with existing strict validators/quality replacement | Compare association and ownership semantics before integrating |
| Playback-time metadata refresh and instance-bound auto skip | Existing cached PlayerAPI/UID skip is different | Adapt to Classic queue reservations and file-status rules |
| Verified different-track duplicate routing | Not ported | Integrate URI-based canonical lookup, suffix expansion and quality upgrade destinations |
| Album URI in final provenance/tags | Cached album_uri exists; final rich tagging not ported | Carry through merge/tag/publication without losing existing metadata |
| LogLevel 0/1/2/4 and independent bounded diagnostic lanes | Not ported | Reconcile with existing Soggfy diagnostics/settings and privacy behavior |
| Deterministic sanitizer fuzz campaign | Not ported as an upstream campaign | Add after choosing the capture/identity boundaries to integrate |
| CaptureSpeedLimit menu semantics and 1/2/4/8/10x choices | Intentionally not copied | Keep Classic 1x–30x and Downloads-off effective 1x with selection retained |
| NetworkPatch default-off opt-in | RC83 implementation | Startup-only explicit opt-in with bounded strict INI parsing. Keeps Soggfy loader/delay-import guards; independent of telemetry and SpotX. Local Windows fixtures pass; CI/package and live acceptance remain |

Priority for deeper work: playback/decoder identity and ad isolation first; native
podcast MP3 second; identity-aware duplicate routing/album provenance next; then
metadata refresh, diagnostics and broader fuzz coverage. Capture changes must retain
strict complete-listen validation, Unicode/multiple artists, legacy/custom/podcast
paths, file-based statuses and the pinned client. Upstream's FLAC overlap incident
on Spotify 1.3.8.614 does not establish a fix for Soggfy's historical random pauses.

Separate maintenance remains: transactional installer/SpotX rollback, watch-scan
cost, and native playlist save acknowledgement. RC71 closes the known blind DLL
deletion in uninstall; it does not make the entire installation process transactional.

## RC72 identity milestone — November 5, 2026

Adapted the v1.3-RC6 duplicate-routing concepts and album-URI provenance to Soggfy's
custom path templates and Classic file status implementation. This is an independent
implementation, not the upstream RecordingFile/song_destination architecture.

| Area | RC72 result | Limits |
| --- | --- | --- |
| Album URI | Validated live/cached identity, canonical SPOTIFY_ALBUM_URI tags, conflicting release rejection | Requires available matching local metadata |
| Different-track duplicate routing | Explicit full track-ID conflict routes through 10/14/22-character suffixes under Duplicates | Canonical unknown/legacy data never authorizes routing; mixed conflicting families fail |
| Destination reuse | Matching native or MP3 converted duplicate preferred over vacant shorter suffix | Other converted formats do not establish identity |
| Publication | Recheck under destination lock; move old identity by handle; publish without replacing a concurrent creator | Interrupted rollback can retain .previous recovery file; no automatic crash recovery |
| Classic downloaded state | Filter foreign embedded IDs; require exact tags for suffixed duplicates | Legacy identity-less lookup retained; no full playback proof from tags |
| Metadata through conversion | Copy global and audio-stream tags; real FLAC/Ogg-to-MP3 regression coverage | Container support still determines which tags survive |

Identity inspection is bounded to 2 MiB and recognizes Vorbis/FLAC comments and
MP3 ID3v2.3/v2.4 text encodings. It validates native headers and Ogg metadata CRCs,
without replacing strict complete-capture or FFmpeg decode validation.
The direct decoder/playback identity, ad isolation, native podcast MP3, metadata
refresh/instance-bound skip, diagnostic lanes and sanitizer campaigns listed above
remain open. Classic 1x–30x and the pinned client are retained. RC72 is a candidate
milestone, not upstream feature parity or proof of a live-stall fix.

## RC75 maintenance checkpoint

Installation-directory rollback, bounded watch events and correlated playlist
save results have local regression coverage and passed CI/package verification
at run 216 for source commit b53a2e414397f0814afbe909c6abd012acb880c2. Live
installation, watch and playlist-dialog acceptance remain. See MILESTONES.md
for evidence and NATIVE_IDENTITY_AUDIT.md for the correction to RC74 native
compatibility findings.

RC76 adds independently implemented bounded seeded mutation/model tests for the
current Soggfy APIs. The sanitizer-campaign concept was reviewed in Floggfy
v1.3-RC6 test-capture-fuzz.sh; this does not claim coverage of its unported
identity, MP3 or lifecycle features. Both CI and release builds gate on ASan/UBSan.

RC77 adopts the upstream 0/1/2/4 verbosity and separate bounded diagnostic-lane
concepts with an independent implementation for Soggfy's Classic/INI settings.
It has two queues and files, one worker, no new network telemetry, and no claim
of complete upstream diagnostics parity or disk-latency isolation.

RC78 strengthens existing Classic queue removal with cached playback identity and
policy rechecks. It does not port upstream's native current-song skip or recent
playback metadata refresh. Outstanding queue mutations retain their UID reservations.

## Floggfy v1.4.1 review — November 27, 2026

The repository and release list were rechecked November 27; no newer Floggfy
source commit or release was found.

Floggfy `main` and `v1.4.1` both resolve to `15e1e286ea1ac474be4aff30e6db1541ba790340`; the release list still names v1.4.1 (published November 21) as latest.
The review covers the Saved-date catalog/order, expanded telemetry and diagnostics,
helper-process network controls, offline telemetry suppression, metadata/artwork/lyrics
fallbacks, WebP decoding, podcast MP3 handoff finalization, and upstream cleanup work.
Soggfy already has telemetry privacy filtering, separate default-off NetworkPatch,
metadata/artwork/lyrics handling, AAC/MP3 conversion presets, and podcast paths; these
are not feature-equivalent to Floggfy's broader catalog, process-wide network switch,
or native podcast MP3 flow. Saved-date sorting remains a product/design candidate.
Native MP3 capture remains gated by Soggfy's identity/lifetime/completeness evidence.
The upstream test versions do not validate Soggfy's pinned Spotify 1.3.1.234 client.
Full comparison and port decisions: [FLOGGFY_20261125_REVIEW.md](FLOGGFY_20261125_REVIEW.md).

This review also validates the local file-cleanup race fix: failed new-file writes
mark their open handles for deletion before close, preventing cleanup from deleting a
replacement created at the original path. The Windows history regression and complete
`test-native-windows.sh` suite passed locally with MinGW x64 GCC 16.2.0/MSVCRT;
an isolated full release build and package verification passed as well. The
functional source including this fix passed all four jobs in CI run 260; run
261 independently verified the exact PR-head package and attached it to the
public RC88 prerelease. Live-client acceptance remains separate.

## December 7, 2026 Floggfy v1.5.0 review

[Floggfy v1.5.0](https://github.com/Mainkill1/Floggfy/releases/tag/v1.5.0) adds
layout presets, playlist extraction, improved existing-recording lookup, revised
diagnostic/database locations, hook-status alerts, stronger update protection, and
simpler packaging. Its README says development testing covered Spotify 1.2.97 and
1.3.9–1.3.12; it specifically reports live startup, FLAC capture, and playlist
extraction checks on 1.3.12.2781. These are upstream claims and do not establish
Soggfy compatibility. See [FLOGGFY_20261207_REVIEW.md](FLOGGFY_20261207_REVIEW.md)
for the source-level review and port decisions.

The v1.5.0 discovery source validates mapped x64 image bounds, executable-section
targets, runtime-function boundaries, signature uniqueness, and relationships between
the decoded-output dispatcher and its playback-pump caller. This is a useful design
reference, not a drop-in Soggfy hook: the callback ABI, decoder ownership, Spotify
build, and teardown behavior still require Soggfy-specific proof. No production hook
or updater policy from Floggfy v1.5.0 was copied or enabled by this review.
