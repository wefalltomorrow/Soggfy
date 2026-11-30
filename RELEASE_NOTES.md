# Soggfy v3.0.0-rc.88 - Classic export bounds and safe failed-write cleanup

## Run 317 candidate: near-end paused-clock completion guard — November 30, 2026

Preserves a fully listened track when Spotify's paused media clock trails the
projected position by up to one second, while requiring the final-position
confirmation before marking it complete. The regression covers the lagging
pause and next-track transition. Pinned-client logs later recorded the
Time Adventure near-end case as complete; conversion still correctly refused
to replace an existing MP3 whose recording identity did not match, retaining
the native Ogg.

The exact PR head passed all four CI jobs and independent Windows package
verification in run 317. This is a verified RC88 candidate, not a new public
release. See MILESTONES.md for the package hashes and the remaining runtime
acceptance evidence.

## November 29 run 292 CI and package verification

PR-head commit `24d803d33541b0bfd315074f5bb83d22d8b12221` passed all four
jobs in [CI run 292](https://github.com/wefalltomorrow/Soggfy/actions/runs/46251780793).
Artifact 15307270051 is 3,348,515 bytes (SHA-256
`3826d05dba5557a5dface7318ffe5c0f8950e051141f930f7297254eef1ec93e`) and
contains the 3,350,760-byte RC88 package (SHA-256
`a021f7dd4f479d59a0bc643372b23a70190d3cc832a04403a563fcfd0a5fd632`).
Independent verification passed both ZIP integrity checks, safe paths, all seven
manifest hashes, required content, helper binding, AMD64/PE32+ imports, exact
head/parent checks, and all 27 packaged source/text comparisons. Release
binaries match run 291. Evidence is in
`outputs/verify_run292_independent.py` and
`outputs/Soggfy-run292-package-evidence.json`. This artifact was not installed
or published as a release; runtime acceptance requirements remain open.

## November 29 run 291 CI and package verification

Documentation-only commit 0fc997b58162fc0ba2be8d9807565c76f3361905 passed all
four jobs in [CI run 291](https://github.com/wefalltomorrow/Soggfy/actions/runs/46250153861).
Artifact 15306202639 is 3,347,886 bytes (SHA-256
19589cf37e68587b2ebd75831c95bc3bbe50385e69d48cb7a3040a162613fe2a) and contains
the 3,350,131-byte RC88 package (SHA-256
277584e6df2a7a60a8cdeffeeb89dbf9d959619598bd165cc574f006cad32805). Independent
verification passed outer and inner ZIP integrity, safe paths, all seven
manifest hashes, required contents, AMD64/PE32+ imports, and all 27 packaged
source/text comparisons against the exact commit and parent. The release DLL
and launcher binaries match run 290. Verification details are in
outputs/verify_run291_independent.py and
outputs/Soggfy-run291-package-evidence.json. This CI artifact was not installed
or published as a release.

## November 29 run 290 CI and package verification

The documentation-only PR-head commit f28e3c99ceafc0ab7dde9ce8f8fbe7cd685fd4be
passed all four jobs in [CI run 290](https://github.com/wefalltomorrow/Soggfy/actions/runs/46248335404).
Artifact 15305766031 is 3,347,268 bytes (SHA-256
64ba70f0b5bf2447d67accafe1b2f28d90d7e56e14d55c576bc216fef5a08a24) and contains
the 3,349,438-byte RC88 package (SHA-256
d675fafd36773b76837bd16a10ff4083afc86a94bc5f79f1298c8cf5e8b2288b). Independent
verification passed both ZIP integrity checks, safe paths, all seven manifest
hashes, required contents, AMD64/PE32+ imports, and all 27 packaged source/text
comparisons against the exact head and parent. The release DLL and launcher
binaries are byte-identical to run 289. Verification details are in
outputs/verify_run290_independent.py and
outputs/Soggfy-run290-package-evidence.json. This CI artifact was not installed
or uploaded as a release.

## November 29 near-end pause transition follow-up

Fixes a reproduced natural-completion edge case: when the media clock's last paused sample trails a track transition by 394 ms, preserve the confirmed near-end listen instead of discarding it. The accepted lag is bounded to 500 ms; a regression confirms that a pause with 600 ms remaining still does not count as a complete listen. The focused and full Windows test suites pass. The fix is included in the run-289 PR-head package described below; this prerelease remains separate from an official release.

## November 29 run 289 verification update

PR-head commit 7e981f1c3849782f25cec56a00c20129b125730a passed all four jobs in [CI run 289](https://github.com/wefalltomorrow/Soggfy/actions/runs/46244562941): native regressions, both seeded ASan/UBSan campaigns, and Windows release/package checks. Artifact 15302849619 is 3,346,484 bytes (SHA-256 b71b2c8495084ad34a04e435074b3b9ff7c859dcd2cde051bc3ccc06acf11e7a) and contains the 3,348,666-byte RC88 package (SHA-256 7742797fb0581af27ace7368cf36e20b19ac3193534a78ad2f26044512b080e9). Independent verification passed ZIP integrity and safe paths, all seven manifest hashes, required content, AMD64/PE32+ imports, and all 27 packaged source/text comparisons against the exact head and parent. Verification details: outputs/verify_run289_independent.py and outputs/Soggfy-run289-package-evidence.json.

The installed Soggfy DLL matched run 289 by SHA-256, and the installed pinned Spotify 1.3.1.234 DLL matched its pinned artifact. The submitted trace records 19 listen completions, 18 final publications, and 10 rejected incomplete Ogg streams. Diagnostics contain 1,310 media samples: 1,177 playing and all with exact identity, but only five ready. The latest Mala - Original Mix completion was ready and active, yet conversion left only an incomplete temporary MP3 beside the native Ogg and no final publish_done. This is partial runtime evidence, not proof of provider selection or decoder-to-playback attribution. Live provider/callback/teardown checks, transition and interstitial isolation, exact-instance skip, and the post-fix Classic menu/save-dialog flow remain open. Production native MP3 publication and metadata refresh remain gated on ownership, provenance, completeness, and lifecycle evidence. Live installation, merge, and official release remain separate gates.

## November 29 run 284 verification update

PR-head commit `cf7e41bf4e57a184890a6ffbffd58bf1d8a24350` passed all four jobs in [CI run 284](https://github.com/wefalltomorrow/Soggfy/actions/runs/46220497566). The 3,344,459-byte workflow artifact (ID 15294382521; SHA-256 `6d9879bb66d04d254b2785622c4486bb687245bfbfa2de70a2639a87e8964da2`) contains the 3,346,556-byte RC88 package (SHA-256 `61f1f2ce7ac5e01234b9e93435413cc75d74f78171972c1dffdbbd0463128f31`). Independent verification passed outer and inner ZIP integrity and safe paths, all seven manifest hashes, required content, helper binding, AMD64/PE32+ import checks, and all 27 packaged source/text comparisons against the exact head and parent. The reproducible verifier and report are `outputs/verify_run284_independent.py` and `outputs/Soggfy-run284-package-evidence.json`. Run 284 changes documentation only; its DLL and launcher binaries are byte-identical to run 282. Run 282 remains the runtime test candidate.

The run-279 test installation matches its package DLL exactly (SHA-256 `b247df28755d2d593bba79e73d9aff590d762e7182e311215c7a8e28a826052d`). Submitted logs contain eight complete publication pipelines, five rejected incomplete streams, and two additional streams without a publish record. All 1,622 samples in the accompanying diagnostics are paused, so active playback attribution is still missing. The earlier Generate M3U menu absence preceded run 280’s router-aware context fix; the post-fix menu and save-dialog acceptance remain unverified. Runtime provider selection, callback/teardown lifetime, decoder association, transition isolation, exact-instance skip, and complete capture attribution remain unverified. Native MP3 publication and saved-recording metadata refresh remain disabled; live installation has occurred for run 279, while merge and official release remain separate gates.

Run 282 package: artifact ID `15260684071`; workflow SHA-256 `456302ea8d39ad6ca139291906631a894ea9c447fbe3ac98ec6612b8146e02b7`; package SHA-256 `01494bdf6d205e20f29000f1d059203bf4e48f89b5a1e9338ab9cee20410b6ad`. Independent verification details are in `outputs/verify_run282_independent.py` and `outputs/Soggfy-run282-package-evidence.json`.

Run 273 tested source commit `20035afb012925bc2a8dc9a10ef865545f88d6e7` on November 27, 2026; all four CI jobs passed. Independent verification passed for its Windows package: artifact ID 15184919221 (3,332,789 bytes; SHA-256 `67d6c1c1889c20a0d22663a2b3249563bd742b656858b39a558786164efee739`) contains the 3,334,820-byte RC88 package (SHA-256 `f081f2baed2fbbbcc92f18c4cb7317e89bdcd2b183d893859f8e114239a9698a`). The run-273 package is attached to the existing public RC88 prerelease. See MILESTONES.md for detailed checks and the remaining pinned-client acceptance gates.

The exact PR-head commit `f79e378818ab60b38ef19b1eaa5687222d63dab1` passed all four jobs in [CI run 272](https://github.com/wefalltomorrow/Soggfy/actions/runs/45967978993) on November 27, 2026: native tests, both seeded sanitizer campaigns, Windows maintenance and diagnostics, and x64 package checks. Independent verification checked the run-272 package against the exact tested source. The outer artifact SHA-256 is `79ace462b841aaed547f013fea4909dc345aacbf114a5d7249b9bd1d65d55e1`; the package SHA-256 is `4aa7b7dd55e45c7aed0ac9679f6c9a975fe9148263cc011a6eec018920ed544e`. See MILESTONES.md for the full evidence and remaining pinned-client acceptance gates.

Classic M3U export checks its 10,000-track maximum before appending each
paginated API response. A regression passes a single 200,000-item page and
confirms that export stops without sending a save request.

Failed writes mark the exact open file handle for deletion before closing it.
This prevents cleanup from deleting a different file created at the same path
after the failed file closes. A Windows regression renames the owned file,
creates a replacement at its former path, and verifies cleanup removes only
the owned file.

The validation-helper import verifier accepts both GNU and LLVM PE metadata
formats while keeping the x64 architecture checks and strict kernel32.dll /
msvcrt.dll import allowlist. Floggfy v1.4.1 was reviewed against its source and
release; no unverified Spotify hooks or production native MP3 capture were
enabled.

RC88 is available as a [GitHub prerelease candidate](https://github.com/wefalltomorrow/Soggfy/releases/tag/v3.0.0-rc.88);
the latest official release remains v3.0.0-rc.61. The independently verified run-282 package is attached to the public prerelease. No official release date is set while pinned-client runtime and live-acceptance gates remain open.

The documentation-only PR head 613acf21d0821efcb3234e1cdf6bf3a3bae053fb (functional parent 2b1ee347786a8729ad171e415a2165a341947efb) passed all four CI jobs in [run 268](https://github.com/wefalltomorrow/Soggfy/actions/runs/45955316436). Its 3,331,409-byte Windows artifact (ID 15178858217) has SHA-256 b2de32354e28416996c068aac8d781c95bc854c3d0376ba10ae42017dfb36a9a; the embedded 3,333,429-byte RC88 package has SHA-256 4d9155df4882961d28748dff4f4de371b52e6f573077e853a16e6a1b1b587f87.

Independent verification passed outer and inner ZIP integrity and safe paths, all seven manifest hashes, required contents, helper binding, AMD64 PE/import checks, and all 27 packaged source/text comparisons against the exact head and parent. Its release DLL, launcher and validation worker are byte-identical to the independently verified run-267 package. The verifier, report, artifact, and package are preserved under outputs/. The public prerelease still carries the run-261 package; run 268 is not attached. These checks verify CI and package contents; they do not establish the outstanding live Spotify runtime compatibility described in MILESTONES.md.

The installed Spotify DLL identity was rechecked November 27, 2026. Runtime provider selection, callback lifetime, decoder association, ad/DJ/interstitial isolation, live installation, and Classic save-dialog acceptance remain unverified; production native MP3 capture and saved-recording metadata refresh remain disabled. See MILESTONES.md for the remaining evidence and separate gates.

## PR-head CI and independent package verification: run 258

Exact PR-head commit a91ca19838dc297e4b39f6c9b02523b9f01708b6 passed all four
jobs in [CI run 258](https://github.com/wefalltomorrow/Soggfy/actions/runs/45835430295):
native regressions, both seeded sanitizer campaigns, and Windows tests, build,
and package checks. GitHub artifact 15125373611 is 3,328,214 bytes with
SHA-256 1909d1de037cde9313ce3678e15312c76fa9592785253c90bd349de7191c276f.
Its embedded 3,330,211-byte RC88 package has SHA-256
f72293040937af0ffe772b9ac01ad2de71c1296982d63a5c4192a83b429a8f58.

Independent verification passed both ZIP integrity and safe-path checks, all
seven manifest hashes, required-content and helper-digest binding checks, AMD64
PE/import checks, and normalized source matching for all 27 packaged source/text
files. The verifier and report are outputs/verify_run258.py and
outputs/Soggfy-run258-package-evidence.json. The package and artifact are
preserved locally; live acceptance, PR merge and official release remain
separate gates.

## PR-head CI and independent package verification: run 257

Exact PR-head commit `15cf607e768e3035c833dd673017db3ad9895a7e` passed all four
jobs in [CI run 257](https://github.com/wefalltomorrow/Soggfy/actions/runs/45830489733):
native regressions, both seeded sanitizer campaigns, and Windows tests, build,
and package checks. GitHub artifact `15122994121` is 3,327,714 bytes with
SHA-256 `91e0721524cc73b75fe87e6dc71104f62cd202503f2b28c805c731fc7215f9a5`.
Its embedded 3,329,705-byte RC88 package has SHA-256
`61204629b6c18829e755ce5752f74d8e6c63cd1af9c6ef6ae28e0895bb6fa2fc`.

Independent verification passed both ZIP integrity and safe-path checks, all
seven manifest hashes, required-content and helper-digest binding checks, AMD64
PE/import checks, and normalized source matching for all 27 packaged source/text
files. The verifier and report are `outputs/verify_run257.py` and
`outputs/Soggfy-run257-package-evidence.json`. The run-257 package has not been
uploaded to the public RC88 prerelease; previous assets remain unchanged.

## Earlier PR-head package checkpoint: run 256

Functional source commit ac232c3719a971c18849257b28b2eec3426e9f97 passed all four jobs in [CI run 256](https://github.com/wefalltomorrow/Soggfy/actions/runs/45822129144): native regressions, both seeded sanitizer campaigns, and Windows tests, build, and package checks. GitHub artifact 15120580115 is 3,327,152 bytes with SHA-256 85b76b2b04902cb6c48b92a20addea96436937584b3d679f5da485afa27081d. Its embedded 3,329,128-byte RC88 package has SHA-256 46b6e0bcc19fde1faab5a662b45fa23c1f21a57a3f18ba526f5463c8424468e3.

Independent verification passed both ZIP integrity and safe-path checks, all seven manifest hashes, required-content and helper-digest binding checks, AMD64 PE/import checks, and normalized source matching for all 27 packaged source/text files. The verifier and report are outputs/verify_run256.py and outputs/Soggfy-run256-package-evidence.json. Run 255 passed CI, but its exact ZIP was not independently inspected. Neither the run-254 nor run-256 package was uploaded to the public RC88 prerelease.

## Functional source CI and independent package verification

Exact PR-head commit `1e55d2085d79e1ec5ab4112de60d189e4e68eb7c` passed all four
jobs in [CI run 254](https://github.com/wefalltomorrow/Soggfy/actions/runs/45811303180).
The bound GitHub artifact `15114965495` is 3,326,190 bytes with SHA-256
`c0d3ba92876ea8afbbf46f3dd982be90b7c14533e6c64772cdcf513b0da63f2d`; the
3,328,201-byte RC88 package SHA-256 is
`141b6b034c811bb0c1de4d249408d18ab747e7b3e2329d52678cbf97dcdff7d5`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and all 27 packaged source/text comparisons. Full evidence is in
MILESTONES.md and `outputs/Soggfy-run254-package-evidence.json`; the verifier
is `outputs/verify_run254.py`. The package has not been uploaded to the public
RC88 prerelease; existing assets are preserved.

## Acceptance gates

The pinned Spotify DLL identity is confirmed, but runtime provider selection,
callback completion and synchronized teardown, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip still require direct runtime evidence. Production native MP3 capture and
saved-recording metadata refresh remain disabled pending provenance,
completeness, ownership, freshness, and lifecycle evidence. Live Spotify
installation/restart and Classic save-dialog acceptance have not been
performed. PR #64 remains unmerged; this RC candidate is not an official
release, and official release remains a separate gate.

## RC87 background - supervised artwork validation foundation

The build-pinned helper now decodes bounded static PNG and 8-bit Huffman JPEG
images in a separate process. Image dimensions and format properties use a
distinct reply protocol; the audio reply remains unchanged. The shared
supervisor retains restricted handle inheritance, suspended launch into a job,
cancellation, deadlines and exact reply checks. Artwork has a 4 MiB encoded
input limit, 32 MiB decoder allocation quota and 128 MiB process memory limit.

PNG CRCs, complete framing and every row/pass are checked. JPEG requires
explicit Huffman tables, exact framing and strict decoder error handling.
Valid progressive JPEGs may end after an earlier complete scan, so successful
decoding does not establish original download completeness or provenance.
Saved-file metadata refresh and artwork replacement remain disabled.

All four jobs passed in CI 42485859840 at source
4376d13fbf893b1fb252101e047195570592cd3c. Independent MinGW package verification
passed for SHA-256 5236268bc1cd3f2c478fb151506de95198c975faa8d220f26506e6eb7260201f.
Live installation, Spotify restart, merge and official release remain separate gates.

## RC86 background - retain originals when FFmpeg reports errors

Native and manual conversion now reject FFmpeg error output even when the
converter exits with code zero. Both encoding and final audio validation run
at error log level. The first stderr byte invalidates that attempt and stops
its supervised process tree; temporary output is removed and the original is
retained. The existing native AAC preset fallback remains available.

A fixed pipe detects errors without storing logs or starting a reader thread.
An explicit handle inheritance list passes only that pipe and NUL standard
input/output to the converter. Custom converters and PowerShell wrappers must
keep stderr empty on success; informational output can use stdout.

Local native, PowerShell 7 and PowerShell 5.1 tests cover zero-exit diagnostics
and pipe-filling output in both stages, clean real FFmpeg conversion, original
retention, conflicts, deadlines and descendant cleanup. A real damaged-MP3
regression proves rejection when a wrapper masks the decoder exit status.
All four jobs passed in CI 42475271762 at source
2d5e9f0cc9f90d47acdb7f7f1a8ff618324535ca. Independent MinGW package verification
passed for SHA256 73aadca9632c7ad87d51e096d23429b271b46aa7d83754d526028c29700f8825.
The validation helper and launcher match the original RC85 binaries. No live install,
Spotify restart, merge or official release is implied.

## RC85 background - reject ambiguous late retention

An unfinished capture first retained after two overlapping listens have queued
could previously bind to whichever listen appeared first. RC85 scans the eligible
batch before binding. Shared candidates become persistent rejection markers:
neither they nor a competing ready candidate can publish for affected listens,
even after one listen is removed. Markers retain the bounded completion deadline
and are pruned when expired or when no affected listen remains. Each affected
listen remembers the conflict, so decoder failure, reuse or marker expiry during
deferred selection cannot make a competing capture publishable.

Fixtures cover the fast-transition overlap that postpones retention, both queue
orders, active/completed Ogg/FLAC markers, ready competitors, unrelated captures,
and expiry. Earlier-generation retention remains unchanged when established
before the next listen queued. Diagnostics include retention_conflicts.
Local regression and production compilation passed; full CI/package verification
is pending at source commit. Native identity and future/preload ownership remain
unverified, and no live installation or restart is implied.

## RC84 background - reject shared capture ownership

Completed captures that match two queued listens are now rejected before either
listen can consume them. Previously, processing order could label a timing-only
candidate with the first matching listen. The check covers both formats together,
removes disputed candidates so they cannot be reused after a listen is removed,
and preserves unrelated candidates and existing completed-generation retention.
Diagnostics include the number of shared candidates for each affected listen.

Local regression fixtures pass for Ogg, FLAC, mixed-format conflicts, reversed
queue orders and retained ownership. These cases also run in both sanitizer
jobs. Full RC84 CI/package verification is pending at source commit. This is a
conservative ambiguity rejection, not verified native playback identity; future
listens, preloading and exact decoder lifetime remain separate requirements.

## RC83 background - explicit connectivity workaround

**Upgrade behavior:** the legacy Windows connectivity override is now off unless
SpotifyHistory.ini contains exactly NetworkPatch=1 under [To Disk]. Earlier Soggfy
builds applied it unconditionally. If you rely on that workaround, add the opt-in
before restarting Spotify with this candidate. Missing, duplicate, malformed or
unreadable settings leave the override off; INIs larger than 64 KiB also opt out.
Plain ANSI, BOM-marked UTF-8 and BOM-marked UTF-16LE files are supported.

The setting is startup-only. Classic settings saves preserve external INI edits;
they neither change the active override nor detach existing COM hooks. Disabled
startup skips connectivity import discovery, writes and retries. Enabled startup
retains Soggfy's loader grace and unresolved delay-import safeguards. Telemetry
filtering, SpotX, capture and playback-speed controls remain independent.

Local Windows fixtures exercise disabled discovery using an invalid module,
normal/delayed import mutation, strict INI parsing, restart-only state and settings
persistence. Full CI and independent RC83 package verification are pending at
source commit. No live installation, restart, merge or official release is implied.
The other unfinished milestones remain listed in MILESTONES.md.

## RC82 background - validation helper deployment foundation

The release build compiles the pinned Vorbis/FLAC helper, strips it, verifies
x64 PE imports, and embeds its finalized SHA-256 into the DLL trust entry point.
Packaging requires that binding and includes identical helpers beside both DLL
copies, their checksums, and the Vorbis/FLAC redistribution licenses. CI requires
the release helper to match the exercised offline helper byte-for-byte.

The installer copies the helper under a name containing its build hash before
publishing the DLL. Missing/tampered package helpers and same-name conflicts fail
before process control. Existing older helper builds are retained for rollback.
Uninstall checks helper ownership before mutation, removes the current helper
when no DLL backup exists, and retains it when restoring a backup that may depend
on that helper build. The descriptor is installation metadata, not runtime trust.

Saved-recording rewriting remains disabled. Filesystem security/stream/attribute
preservation, incoming artwork policy and the production coordinator are still
unfinished. Native playback identity and MP3 capture remain separate milestones.
Full RC82 CI and independent artifact verification are pending at source commit;
live installation, merge and official release require separate authorization.

## RC81 background - validated metadata preparation

The cached collector retains validated line-synchronized lyrics, including line
start times supplied by syllable-synchronized cache data. Matching plain text
does not discard that timing. Syllable-level timing is not represented.

Offline saved-recording work now includes owned-file inspection, bounded minimal
text changes, full reference Vorbis/FLAC decoding, isolated Windows validation,
exact decoded coverage agreement, independent output verification and private
staging. Transaction fixtures exercise held identities, rollback, competing
creators and a real settings-generation publication guard. The preparation path
passes twelve real-audio cases locally with byte-identical decoded audio.

These prototypes do not rewrite saved recordings in production. Filesystem
security/streams/attributes, trusted helper deployment and production coordination
remain unfinished; incoming artwork is currently ignored and existing artwork
retained. The validation worker is not included in this package. Native playback
identity, podcast MP3 capture and other open work remain in MILESTONES.md.

RC80 remains independently package-verified. CI 42449594271 passed all four jobs
for the earlier validator/lyrics/transaction work. Subsequent integration and
this exact RC81 package require their own full CI and independent verification.
Live installation, launch, merge and official release remain separate gates.

# Soggfy v3.0.0-rc.80 - bounded native metadata comments (test build)

Ogg/FLAC taggers now use the same bounded comment reader as native recording
identity checks. Their writers reject oversized comment bodies and counts
above 100,000 instead of producing metadata their readers cannot accept.
Tests cover framing, every truncated prefix, stale failure output, raw custom
fields, Unicode, duplicate artists and writer/reader limit agreement.

This supplies a common metadata representation for future saved-recording
refresh. It does not yet update tags in existing files; complete owned-file
inspection, artwork policy and guarded replacement remain unfinished. See
METADATA_REFRESH_DESIGN.md for the implementation requirements.

RC79 passed all four jobs in CI run 42443510851 and independent package
verification, including source/merge tree agreement and preservation of earlier
packages. RC80 has passed local diagnostic tests; CI/package verification is
pending. Live installation, launch, merge and release remain separate gates.

# Soggfy v3.0.0-rc.79 - same-instance metadata refresh (test build)

When a listen completes by pausing at its natural end, its final corroborated
metadata now updates the completed snapshot. Further observations may refresh
a completed candidate while it is still waiting for audio association. The
client URI/playback ID and listen generation must both match; legacy labels,
repeats and transitions cannot refresh another listen. Completion coverage and
duration stay fixed, and already queued publication jobs remain immutable.

Missing optional fields no longer erase previously observed artwork, track,
genre or album artist for the same exact instance. Active snapshots move the
incoming artwork without another copy. The portable Media value type supports
regressions in native, Windows and ASan/UBSan suites.

RC78 passed all four CI jobs and independent MinGW package verification at
commit e7ec7bbbb5c2df8ccf59629e8d5f933607050fdb, run 42442391256. RC77 and the
initial RC78 attempt failed on a test-only C signal name collision; the fixture
was qualified and the corrected run passed. No RC77 package was produced.
RC79 CI/package verification is pending. Native identity/capture milestones
and separately authorized live acceptance, merge and release remain open.

# Soggfy v3.0.0-rc.78 - playback-bound Classic queue work (test build)

Classic queue lookups and retained queue events now belong to the cached player's
observed playback ID and current URI as well as its queue revision, settings and
status epoch. A repeat, track change, missing snapshot or changed skip policy
invalidates a delayed lookup before queue removal. Ordinary timeline updates do
not invalidate it. Per-entry UIDs and outstanding mutation reservations remain.
When playback identity is absent, the legacy queue safeguards still apply; this
is not native decoder binding or permission to skip the currently playing track.

Regression tests reproduce the stale repeat lookup before the fix and cover
track changes, missing state, policy changes, retained event replacement and
same-instance position updates. Added collector tests validate seconds/milliseconds,
pause/buffering, 1x/2x/10x/30x, end clamps and invalid clocks. The existing position
conversion was correct and has not changed.

RC78 requires full CI and independent MinGW package verification. Native playback
ownership, podcast MP3 capture, metadata refresh and live acceptance remain open.

# Soggfy v3.0.0-rc.77 - bounded logging and Classic log levels (test build)

Classic Log detail selects 0 (off), 1 (completions/problems), 2 (activity) or
4 (diagnostics). Fresh installs default to 1. Existing INIs without LogLevel
preserve their Log/DebugLog behavior; explicit invalid levels normalize to 1.

Activity and diagnostics use separate fixed 128-record queues and separate
5 MiB capped files. Producers try the queue lock without waiting, sanitize control
characters and avoid splitting UTF-8. Overflow counts belong to each lane. The
disk worker alternates lanes and rechecks log level before writing. It is still
one worker: a slow disk can delay both lanes. Diagnose includes both file tails.

Local regression coverage checks saturation, eight concurrent producers, Unicode
truncation, settings/legacy setters, actual file separation and lowering verbosity
before drain. RC77 requires the full MinGW and sanitizer CI/package checks.
RC76's two 20,000-iteration ASan/UBSan campaigns passed. Unicode punctuation
corrupted during documentation editing is restored in this candidate.

Native playback ownership, podcast capture and the remaining milestones are open.
Live installation, merge and official release retain their separate gates.

# Soggfy v3.0.0-rc.76 - sanitizer coverage and optional FLAC artwork (test build)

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

# Soggfy v3.0.0-rc.75 - maintenance reliability (test build)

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

# Soggfy v3.0.0-rc.74 — client playback boundaries (test build)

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

Correction (November 8, 2026): the original compatibility check searched
Spotify.exe, but the decoder implementation is in Spotify.dll. Both upstream
anchors occur uniquely in the pinned DLL, and the upstream dispatcher and
Ogg/FLAC ownership discovery succeeds on a relocated static image. The earlier
incompatibility conclusion was incorrect. RC74 itself adds no private-memory
reads; playback-ID layout, lifetime and live integration still require validation.

Includes RC63–RC73, Classic UI, file-based status, Unicode/custom/legacy/podcast
paths, strict Ogg/FLAC validation, MP3 320 kbps and 1x–30x. Downloads off stays
at effective 1x and preserves the selection. Full CI and package verification are
required. This candidate does not authorize installation, merge or release.

# Soggfy v3.0.0-rc.73 — decoder-event isolation (test build)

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

Includes RC63–RC72, Classic UI, Unicode/custom/legacy/podcast paths, file-based
status, cached PlayerAPI metadata, per-entry UIDs, strict Ogg/FLAC validation,
MP3 320 kbps and 1x–30x controls. Downloads off remains effective 1x without
changing the selected speed. Full portable and Windows CI/package verification
are required. Spotify 1.3.1.234.g59d6bf59 live validation is separate; this candidate
does not authorize installation, merge or official release.

# Soggfy v3.0.0-rc.72 — track identity and album provenance (test build)

RC72 completes a selective duplicate-routing and album-tagging milestone against
Floggfy v1.3-RC6. Different full Spotify track IDs at the same configured filename
route into Duplicates with 10-, 14-, then 22-character suffixes. Matching existing
duplicate files take priority over vacant shorter suffixes. Custom hierarchy and
Unicode names are retained. Legacy identity-less files remain in their established
namespace; an explicit valid foreign ID is required to create a duplicate route.

Album URI is validated in the bridge, carried through cached enrichment, and
embedded as SPOTIFY_ALBUM_URI. Conflicting IDs reject enrichment. Both native and
manual conversion preserve container and audio-stream tags, fixing metadata loss
on Ogg-to-MP3. Classic filters explicit foreign IDs and requires an exact embedded
track ID to recognize a suffixed duplicate; filename suffixes alone are insufficient.

Identity inspection supports native Vorbis/FLAC and MP3 ID3v2.3/v2.4 text tags,
including UTF-16. It reads at most 2 MiB, validates metadata structure and Ogg CRCs,
and does not claim full audio validation. Other formats retain legacy lookup behavior;
they cannot establish a duplicate identity. Mixed foreign/unknown destination
families and exhausted suffixes fail without replacing existing files.

Quality upgrades lock the previous recording, move it by handle, then publish the
complete staged file without replacement. A concurrent creator is preserved. If
interruption or a concurrent creator prevents rollback, the complete previous file
remains at a .complete-<process>-<sequence>.previous recovery path. This is not a
crash-atomic two-file transaction or automatic recovery implementation.

This candidate includes RC63–RC71. Full portable/Windows CI and package verification
are required. No live installation, merge or official release precedes separate
Spotify 1.3.1.234.g59d6bf59 validation. Decoder ownership/ad isolation, native podcast
MP3 capture and historical playback stalls remain outstanding; see UPSTREAMS.md.

## RC71 (historical)

RC71 includes RC70 and selectively adapts allocation and launcher safety from
Floggfy v1.3-RC6. Buffer growth now owns each allocation before vector insertion,
recovers spare capacity after allocation failure, and avoids empty-buffer copying.
The launcher reads bounded PE headers and rejects incompatible or malformed inputs
before stopping Spotify. It does not load binaries to inspect their architecture.

Uninstall requires version.dll from the matching complete Soggfy package. It hashes
the installed DLL under a read lock, refuses mismatches even with -Force, and
rechecks identity before deleting by handle. A missing target with an existing
backup is retained for manual recovery. Matching installations restore the backup
without overwriting a new destination; settings removal remains optional.
Scripts/ConverterProcess.cs must remain beside Uninstall.ps1 and PostProcess.ps1.

New regression gates cover allocation failures, rejected launcher inputs and
uninstall ownership under PowerShell 5.1 and 7. UPSTREAMS.md records the larger
playback-identity, ad-isolation, native podcast MP3 and duplicate-routing work still
missing. This candidate does not establish resolution of historical playback stalls.
Preserve RC63–RC70. Installer transactions and live validation remain outstanding.
No live installation, merge or official release is part of RC71.

## RC70 scope (historical)

RC70 includes RC63–RC69 and follows up the conversion limits from the maintenance audit. The target remains Spotify **1.3.1.234.g59d6bf59, Windows x64**. Live validation is still required; historical random pauses and decoder stalls are not established as fixed.

## RC70 changes

Manual encoding and validation now share a configurable deadline. The default is
five minutes plus one second per 64 KiB of input, capped at six hours; use
-TimeoutSeconds to override it. Executables and PowerShell wrappers start suspended
and join a supervised Windows job before running, so their descendants are stopped
on timeout or when the parent PowerShell process ends. The watcher can continue
after a hung converter. Normal timeout cleanup removes partial output and retains
the original; forcibly killing PowerShell can leave a temporary output.

Fresh native conversion now holds the same read protection as retries, preventing
writers or replacements throughout encoding and validation. Both conversion paths
reopen sources for deletion, compare file identity, size and timestamps, and delete
through that handle. A replacement or changed source is retained.

Tests cover encoding and validation hangs, descendant cleanup, the shared deadline,
Unicode/metacharacter wrapper paths, watcher recovery, locked sources and replacement
at deletion. Both Windows PowerShell 5.1 and PowerShell 7 run the manual suite.
Scripts/ConverterProcess.cs is included and required beside PostProcess.ps1.

Preserve RC63–RC69. Recurring full watch scans, nontransactional installer writes,
uninstaller ownership after external DLL replacement, and live playback/API behavior
remain limits. No live installation, merge or official release is part of RC70.

## RC69 changes

Native and manual encoding now fail on decoding errors rather than accepting a playable partial output. The built-in AAC fallback also recognizes the three unsuffixed M4A presets; custom commands remain explicit. MP3 stays at 320 kbps.

Manual conversion resolves relative paths and validates watch mode before changing files. Watch mode reconciles the directory after each pass, retries busy files with bounded backoff, and continues past individual failures. Files arriving during conversion are picked up on the next pass.

Queue reads and removals have bounded waits. Run ownership prevents old work from unlocking a replacement player's operation. Unsettled removals reserve their URI/UID so a retry cannot submit the same entry twice.

A separate 4,096-entry match-result cache avoids recompiling expressions when a working set exceeds the 512-expression cache. Repeating 640 unchanged queries produces 640 cache hits with zero new compilations in the regression fixture.

M3U export follows capped API pages and checks every track in batches of 128. Duplicate playlist entries retain their order. Incomplete responses, failed calls and limits produce an error instead of silently truncated exports. Saving stages a complete file before replacing an existing playlist. Visible-row fallback is identified in the message.

Settings flush accepts a newer coalesced save instead of waiting forever for the superseded version. The persisted generation and failure result are read together.

Installation checks the DLL before stopping Spotify or starting SpotX. Packaging preserves older archives and replaces a same-version ZIP only after the new archive finishes successfully. Windows publication/settings/logging/metadata/quality checks now run in both CI and release workflows; regression tests cover the new fixes.

At RC69, manual FFmpeg had no deadline and source deletion had a replacement window;
RC70 addresses those limits. Automated checks are not live Spotify validation.
Historical pauses/decoder stalls and live API variants remain unverified.

## RC68 changes

Large-library status lookup filters impossible filenames before running the existing matching expressions. An unchanged directory rescan preserves cached matches, while deleted/locked files and unreadable matching candidates are rechecked. A local assertion-enabled diagnostic benchmark of 32,768 files and 128 misses fell from about 46 seconds in RC67 to 0.55–0.81 seconds, with zero regex checks and a sub-millisecond warm lookup. This measures synthetic misses on local storage, not live Spotify or every naming layout; title-free custom templates retain full matching.

Directory traversal is bounded by 100,000 files, 10,000 scheduled directories and depth 12. Incomplete scans, unavailable roots and skipped reparse directories report uncertain status rather than downloaded/absent conclusions. New requests cancel obsolete native work; a seven-second cooperative deadline returns only completed queries. Blocking OS calls or a single regex call cannot be interrupted by that deadline. Positive status still means filename association and a readable nonempty file, not full audio verification.

Visible rows are queried in sequential pages of 128, deduplicated by URI and prioritizing the viewport. Navigation, a new refresh or configuration invalidation stops obsolete pages. Pending queue events are tied to their player, settings epoch, skip policy and age. Events received while skipping is disabled or no player exists are discarded; replacement players use a fresh snapshot.

The manual PostProcess script now requests MP3 320 kbps, validates nonempty output by full decoding, uses a unique temporary name and publishes without overwriting a raced file or directory. Failure preserves the original. Equal/higher-quality retained native files can retry conversion when a capture reaches the existing-file branch. Retry requires recognized Ogg/FLAC headers and full source decoding, preserves the existing original even when keep-original is off, and never overwrites a destination. This is not a background retry: Skip Downloaded can prevent that capture attempt; disable it for a replay or use the manual converter.

Windows maintenance checks share one runner, require real FFmpeg codec tests in CI, and cover failed/recovered FLAC and Ogg conversion, corrupt source/output, manual conversion conflicts and original retention. Checked procedure-pointer loading replaces incompatible casts. Classic UI, 1–30x behavior, Downloads-off effective 1x, cached PlayerAPI/per-entry UIDs, Unicode/legacy/podcast layouts, strict capture validation and file-based status remain intact.

## RC67 overview

RC67 addresses the RC66 maintenance review and includes RC63–RC66. PR #64 remains a test candidate pending live validation on Spotify **1.3.1.234.g59d6bf59, Windows x64**. It does **not** claim to eliminate decoder stalls, random pauses or historical missing-stream failures.

## RC67 changes

An existing conversion destination previously allowed the native capture to be deleted even when that destination was a directory or empty file. RC67 rejects invalid/unreadable destinations, checks actual audio decoding, and retains the native original for every pre-existing destination. A newly converted file must decode successfully with nonempty audio before it can be published and the original removed. No conflicting destination is overwritten. Full decoding adds conversion work; it is a preservation safeguard, not an encoder speed claim.

FFmpeg now runs in a supervised Windows process job. The whole conversion/validation transaction has a size-based deadline (five minutes plus one second per 64 KiB, capped at six hours), and capture cancellation stops the converter and its child processes. Failure keeps the native audio and reports the reason. The pending-save queue is still bounded; sustained throughput overload can still fill it.

Status replies carry the UI session and request ID, preventing a timed-out reply from completing a later request. Identical work shares one promise; queued requests and status caches have limits. Publication and matching-setting changes invalidate results, queue results expire after three seconds, and failed removals require a fresh lookup. A newer queue event or changed player prevents an older lookup from removing obsolete entries.

Downloaded results are reconciled against readable, nonempty files under the applicable configuration. Ambiguity warnings, Unicode/multiple artists, legacy naming and podcast/custom extensions remain supported. The directory index refreshes on publication/root changes and after ten seconds; externally added files can take that interval plus the next UI/queue poll to appear. Queue decisions can be up to three seconds old. Status remains filename/file based, not a full audio integrity scan or persistent database.

Compiled expressions (up to 512) and matches are reused within each directory-index generation. A dedicated status worker keeps scans out of the metadata worker. The Windows benchmark checks 128 misses against 2,048 files: a cold lookup performs 786,432 regex checks; the repeated lookup performs zero and recompiles nothing. This is synthetic repeated-work evidence, not a guarantee for a different library or storage device.

New automated cases cover late/empty replies, bounded requests/maps, invalidation, queue/player changes, malformed headers, deleted/locked/ambiguous files, conversion conflicts, failed/empty/corrupt output, publication races, timeout/cancellation and child-process termination. A local real FFmpeg smoke test covers MP3 320 kbps encoding, full decoding, corrupt existing audio and header-only audio. Unknown or unreadable existing source files remain protected from replacement.

## RC66 changes

RC65 could wait indefinitely for a new title after the same song restarted. RC66 observes a natural end and backward timeline reset, then requires one second of continuous playback before confirming a same-title repeat. Each listen has a distinct generation. A delayed title can relabel the new instance within two seconds of the original reset, preserving its start and emitting no duplicate completion. An earlier title can resolve the transition before repeat confirmation.

The accelerated clock distinguishes newer raw backward timeline movement from ordinary SMTC timestamp refreshes. Actual resets reach the listen tracker; refreshed extrapolated positions retain monotonic progress. Seeks, missing coverage, invalid observations and interrupted confirmation fail closed. Progress across a speed change is judged using the preceding speed. Completed-listen times and capture deadlines refer to the original transition, not delayed confirmation. Retained captures also require the original generation.

The same minimal six-second repeat fixture fails on RC65 and passes on RC66. Portable tests cover combined clock/listen behavior at 1x, 2x, 10x and 30x, delayed titles and durations, multiple repeats, seeks, pauses, stale timestamps, invalidation, rate changes and retained-capture ownership. Live Spotify behavior remains unverified. Raw resets must be distinguishable; very short or sparsely reported accelerated repeats can remain unrecognized. These timeline heuristics cannot distinguish every manual seek near a natural end from a repeat. No stable track-ID source is added.

## RC65 changes

A track transition previously deleted an active capture even when its completed listen was waiting for a final Ogg EOS or FLAC frame. That candidate now survives until the listen's existing ten-second deadline. It remains subject to the shared memory budget, strict codec completeness and the unchanged -20/+3-second start window.

Retained audio belongs to the original completed listen. Later transitions cannot claim it or extend its deadline. Retained buffers are removed when their listen is queued, rejected or expires. If a second retained candidate is incomplete, selection waits; multiple complete matches or an unresolved competitor at the deadline fail closed. This can reject a complete candidate when association remains uncertain.

Portable tests exercise the shared production policy, real Ogg validation, FLAC frame coverage and a natural 30x listen transition. They do not exercise live Spotify callbacks or the full Windows worker. RC65 selectively adapts Floggfy commit f80dfdd. RC66 adds repeat/delayed-identity handling separately; network changes remain excluded.

## RC64 changes

The capture worker previously called Windows media APIs and optional artwork retrieval synchronously. A slow call could prevent it from draining captured audio during that wait. A dedicated observer now performs those reads, while capture polls bounded snapshots from memory. This is a concrete blocking path in the source; it has not been established as the cause of the historical Spotify stalls.

Each snapshot carries its original observation time, sequence and settings revision. Changes to speed, Downloads/capture epoch or settings reject outstanding results, including settings that change away and back before Windows responds. The accelerated position clock is retained, and an obsolete result cannot advance that clock.

Samples older than three seconds, invalid samples and skipped observations fail closed. Missing observations still invalidate listen coverage; keeping capture responsive does not waive complete-listen or Ogg/FLAC integrity checks. Optional artwork can delay the observer, but no longer the capture worker. If that delay exceeds coverage limits the listen remains ineligible.

The Windows regression uses a deliberately blocked provider to check continued polling/queue draining, stale or failed reads, settings changes and stop/restart behavior. Portable tests check 30x timing, pause/resume and variable delivery delays. These are automated boundary tests, not a live Spotify reproduction.

This selectively adapts Floggfy's observer boundary. Network defaults, late-capture retention, repeat handling and normal-speed timeline rewrites are not part of RC64.

## Included RC63 changes

RC62 checked playback state before starting a retry, but its real reset helper then waited for Spotify's queue lookup and insertion. A pause during those waits could still be followed by a skip. RC63 rechecks state after each queue operation and cancels pending recovery if playback is paused or unknown, Downloads is disabled, accelerated recovery is no longer enabled, the track changes, or the PlayerAPI instance changes.

The watchdog continues observing state transitions while a queue operation is pending. An observed pause/resume invalidates that operation, clears the retry budget and restarts the grace period. Clearing the monitor retains its operation lock until outstanding work settles. Pause/resume diagnostics record evidence without guessing who caused the pause.

The 30x maximum, Downloads-off effective 1x behavior, Classic interface, file-based status, cached PlayerAPI queue skipping, optional artwork tagging and strict capture-integrity validation are preserved.

The Windows DLL build explicitly links MinGW's supplied floating-point environment object to resolve a missing runtime symbol with the updated CI toolchain. The existing msvcrt target is preserved.
The optional launcher now statically links its MinGW runtime dependencies as well. Both binaries are checked for unwanted external MinGW DLL dependencies during CI and release packaging.

## Validation and limits

A new integration test loads both the real reset helper and recovery monitor, delaying queue promises to reproduce the RC62 failure. It covers pause/resume, setting changes, track/player changes, rejected operations, single-operation locking and normal successful recovery.

Spotify can already have accepted a queue insertion before cancellation is observed; a queued copy may remain even though RC63 cancels the pending skip. This is not an atomic queue transaction. A pause/resume entirely between observations cannot be detected. Live validation on Spotify 1.3.1.234.g59d6bf59 is still required.

Historical evidence remains limited: Simon Posford - Wish You Weren't Here reported playing=0 around 45.352 seconds, with no established cause. Echosmith - Cool Kids stopped decoder progress at 30x in the RC59 log. These are separate from the reproduced queue-operation race.

## Live test

1. When the separate live test is authorized, close Spotify fully, extract the RC70 Windows x64 ZIP and install using Scripts/Install.ps1. Confirm the package VERSION and version.dll file properties identify 3.0.0-rc.70. Enable Debug logging.
2. With Downloads enabled at 30x, check normal complete MP3 output and skipping of existing Unicode/multi-artist files.
3. Pause during a stalled track or recovery attempt. Leave it paused past the recovery deadline; it should stay paused. Resume and confirm there is a fresh grace period before any further recovery.
4. Disable Downloads during a stall/retry and check that playback returns to effective 1x without losing the selected speed. Re-enable Downloads to restore it.
5. Retest Cool Kids, Wish You Weren't Here, Murder-Death-Kill and Intoxicated (Radio Edit). Send the resulting Soggfy.log and note whether pauses were deliberate, whether any duplicate queued track remained, and whether the saved MP3s play through.
6. Compare a short 1x run and several natural transitions at 30x. Include tracks with artwork; change speed and toggle Downloads while playback is active. Watch for repeated `media snapshot unavailable or stale` entries, lost start detection or premature green checks. Existing valid files should still be recognized from disk.
7. Include natural transitions followed by a quick manual Next, several similar-duration tracks, and FLAC if available. Check that a late complete file receives the correct track's metadata and that skipped tracks are not saved. Compare RC64 separately; preserve both logs. Association failures now include `retained_active`, the number of unfinished retained candidates.

8. Run Repeat One for at least three plays at 1x and 30x, with skip-downloaded disabled for this test. Include a normal transition where the displayed title lags, then pause/resume and manual Next. Check `listen_instance` generations, one completion per full play, correct titles and playable MP3 320kbps output. Reusing an existing valid file is expected; a repeat should not create a duplicate filename. Preserve the RC65 package and log for comparison.

Relevant diagnostics include listen_instance (phase 0 tracking, 1 awaiting identity, 2 provisional repeat), pause_observed, resume_observed, recovery_aborted_state_changed, retry_1/retry_2, skip_stalled, decoder_probe, listen_complete, publish_done and failed. A publish_done entry alone does not prove a newly converted MP3, since existing files can follow a reuse path.
