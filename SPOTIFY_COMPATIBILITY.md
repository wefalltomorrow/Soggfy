# Spotify client compatibility

## Floggfy v1.5.0 compatibility target

Floggfy v1.5.0's [release notes](https://github.com/Mainkill1/Floggfy/releases/tag/v1.5.0)
say it was tested with Spotify 1.3.9, 1.3.11, and 1.3.12. The project's
[Windows x64 README](https://github.com/Mainkill1/Floggfy/blob/v1.5.0/README.md)
lists a broader development-test range: 1.2.97 and 1.3.9 through 1.3.12. It
names exact build 1.3.12.2781 for live startup, FLAC capture, and playlist
extraction checks. These are upstream-reported test targets, not evidence that
Soggfy supports them or that every patch build in a family behaves identically.
Record and audit an exact Spotify.dll identity before making any compatibility
claim.

Soggfy's private native hooks are build-sensitive. “The hook pattern matches”
is not enough to claim compatibility: a supported client needs exact-binary
identity, unique hook discovery, calling-convention/layout validation, capture
ownership and teardown coverage, and a live Soggfy trace. Playback-speed
support has a separate decoder ABI gate.

| Spotify Windows x64 build | Soggfy capture | Soggfy playback speed | Evidence / status |
| --- | --- | --- | --- |
| 1.3.1.234.g59d6bf59 | Pinned binary passes unique static capture-signature/function-boundary/layout checks; live capture ownership and teardown remain unverified | Supported only on this exact build | Spotify.dll identity rechecked November 30, 2026 (42,852,224 bytes; SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`). All six capture patterns were unique in executable sections and mapped to expected exception-table function ranges; layout gaps passed the code's consistency limits. Three playback-speed byte fingerprints and the decoder name matched. Static evidence does not prove hook ABI semantics or runtime playback attribution. Spotify was not running during the recheck; recent diagnostics have no active decoder calls. |
| 1.3.10.2586 | Static capture candidate only; unsupported and disabled by exact-build gate | Disabled; fails closed | Exact Spotify AB-signed DLL audited December 1, 2026 (44,297,600 bytes; SHA-256 `1828e414effc4a60a63c946fe304e2c208e7cfe499657fcfce52cc68c8b73a71`). Independent Python PE mapping found each of six capture signatures once in executable code, accepted function sizes and layout gaps. This mirrors the native scanner; the production C++ scanner was not run directly against this DLL. Runtime ABI/ownership remains unverified. Playback-speed discovery and pinned decoder checks fail. See the audit details below. |
| 1.3.11.2657 | Unsupported; do not claim compatibility | Disabled; fails closed | Exact x64 client DLL audited November 30, 2026 (44,248,448 bytes; SHA-256 `d9ac71e4f5e411c26158c429fdce09b4b3027ee0b685c74f4d95efaba7531810`). All six Soggfy capture signatures had zero executable-section matches; playback-speed discovery and pinned decoder fingerprints failed. No Soggfy runtime trace. |
| 1.3.12.2778 | Unsupported; do not claim compatibility | Disabled; fails closed | Exact x64 client DLL audited November 30, 2026 (46,671,232 bytes; SHA-256 `ac10967ba9a920243a1bec9db4f443283c41338c2df27f43c94dcdf1f78db3bd`). All six Soggfy capture signatures had zero executable-section matches; playback-speed discovery and pinned decoder fingerprints failed. No Soggfy runtime trace. |

### Floggfy target-family status

Floggfy v1.5.0's release notes name 1.3.9, 1.3.11, and 1.3.12; its README
also lists 1.2.97 and 1.3.10 in the broader development-test range and names
1.3.12.2781 for specific live checks. Exact patch builds are not stated for
the other listed families. Soggfy's 1.3.12.2778 audit is a different client
build and cannot be carried forward to 1.3.12.2781, which remains unaudited.
Soggfy's 1.3.10.2586 is only a static capture candidate and remains unsupported;
1.3.11.2657 and 1.3.12.2778 fail Soggfy's current static gates. Every target
remains unsupported until Soggfy-specific exact-binary, ABI, ownership, teardown,
and live-runtime gates pass.

The available local file named as the 1.3.12.2781 installer is only 1,024 zero
bytes, has an invalid Authenticode result, and contains no usable client DLL.
No exact 1.3.12.2781 Spotify.dll has therefore been audited. The user can
update Spotify manually to the upstream-tested build if needed; once installed,
record and audit the exact client binary before attempting Soggfy compatibility
work. Spotify was not updated during this review.

### December 1 production capture scanner check

The production C++ DiscoverHookTargets function was run against the exact
installed Spotify.dll identified above and returned Found for all six capture
targets: OggPageSeek=0xebef18, FormatSniff=0xe9c550, FlacInit=0xe95f2c,
FlacRead=0xe9663c, FlacFrame=0xe969f4, and FlacError=0xe959d0. This supplements
the independent static audit with direct execution of the production discovery
code. It verifies pattern selection and layout gates for this exact binary; it
does not establish callback ABI semantics, playback ownership, transition
isolation, or synchronized teardown. The latest supplied diagnostics show
paused playback and no new decoder calls, so live runtime acceptance remains
open. See MILESTONES.md for the complete test method and remaining evidence.

### Local installer identity correction — November 30, 2026

The preserved directory outputs/spotify-1.3.12.2778-readonly/ contains two
Spotify AB Authenticode-valid installer stubs.
spotify_installer-1.3.12.2778.g3410aa379d36-x64.exe has ProductVersion
1.3.12.2778.g3410aa379d36 and SHA-256
afd527ae27a4ff3e654e9e5fbf297735e3135b10dc0dc3bfe4ed52ee58dae37b.
SpotifyFullSetupX64.exe has ProductVersion 1.3.11.2657.gab535a3f4acc and
SHA-256 d3bec6eb33e9216e755783f8a821d90d374172b5f322826110f84dc6614a97f8.
The 1.3.12 file identifies itself as installer_stub.exe; passive PE inventory
found no child container entries. 7-Zip listed both files as PE executables;
isolated extraction produced PE sections and an opaque appended payload that
7-Zip could not open as an archive. Neither installer was executed and no
client Spotify.dll was extracted. A read-only scan of local Spotify install
and update locations found only the pinned 1.3.1.234 Spotify.dll. These files
establish installer identity only, not the client binary or Soggfy
compatibility. Keep the preserved directory and both installers unchanged; do
not infer client support from the folder name.

### Pinned-client static hook audit — November 30, 2026

The installed pinned Spotify.dll was read-only checked by SHA-256 and PE
machine, then compared with Soggfy's current capture and playback-speed
signatures. The six capture signatures each had one executable-section match,
each match was contained by one x64 exception-table function of the expected
size, and the six function RVAs passed the source layout-spacing checks. The
three playback-speed instruction fingerprints at RVAs 0xE9B3A0, 0xE9B518,
and 0xE9B5AB matched, as did the "snd-decoder" identity string. This confirms
that the pinned binary still satisfies the implemented static discovery
guards. It does not validate callback calling semantics, decoder ownership,
track/ad transitions, shutdown, or user-visible behavior; the supplied latest
runtime diagnostics still do not show active decoding. At the time of this
pinned-only audit, exact newer-client DLLs had not yet been obtained; their
later direct static audit is recorded below. This audit does not enable Spotify
1.3.10, 1.3.11, or 1.3.12.

Floggfy's upstream v1.4.2 release notes mention the four builds above, but
those results do not transfer to Soggfy: Soggfy has its own hook patterns,
calling conventions, identity/session model and lifecycle. The latest supplied
Soggfy diagnostics ended at 2026-11-30 04:07:50 UTC with `playing=0`,
`ready=0`, `active=0` for all 4,106 media samples, zero decoder calls in 1,059
probes, and no usable Classic queue matches in 76 queries.

### Direct newer-client DLL audit — November 30, 2026

Read-only PE mapping and signature/function-boundary checks were run against
the exact Spotify x64 client DLLs recovered for 1.3.11.2657 and 1.3.12.2778.
The 1.3.11 DLL is 44,248,448 bytes with SHA-256
`d9ac71e4f5e411c26158c429fdce09b4b3027ee0b685c74f4d95efaba7531810`; the
1.3.12 DLL is 46,671,232 bytes with SHA-256
`ac10967ba9a920243a1bec9db4f443283c41338c2df27f43c94dcdf1f78db3bd`. Both
are AMD64 PE images. None of Soggfy's six current capture patterns matched in
executable sections in either DLL, and playback-speed constructor discovery
and the exact pinned decoder checks failed. Keep both clients unsupported and
fail closed. Spotify 1.3.10 still has no exact client DLL audit. These static
failures give no safe basis for adapting or enabling the Floggfy unified hook.

## Evidence required before enabling a newer client

1. Obtain and hash the exact Spotify x64 client files and record the complete
   client build identity.
2. Add bounded PE fixtures and tests proving unique, structurally valid capture
   targets and decoder targets for that exact binary; ambiguous or changed
   layouts must continue to fail closed.
3. Validate hook calling conventions, object lifetimes, callback draining and
   synchronized shutdown against the matching binary.
4. Run Soggfy on that client and collect traces proving exact playback/decoder
   association through track changes, prefetch, seek/replay, pause/buffering,
   ads/DJ/interstitial transitions, and exact-instance skip behavior.
5. Validate complete Ogg/FLAC publication and the Classic actions affected by
   the capture/session identity on the same build.
6. Validate playback speed separately against the exact decoder ABI before
   widening its allowlist.

Do not copy Floggfy's unified capture hook or enable its update-blocking and
crash-dump controls by inference. Any adaptation must preserve Soggfy's strict
complete-listen validation, playback-speed semantics, UI, output paths, and
retained artifacts.

### Exact Spotify 1.3.10.2586 DLL audit — December 1, 2026

The preserved installer stub
`outputs/spotify-1.3.10.2586-audit-20261201/spotify_installer-1.3.10.2586.g81a118a22460-x64.exe`
is Authenticode-valid from Spotify AB, has ProductVersion
`1.3.10.2586.g81a118a22460`, is 161,310,152 bytes, and has SHA-256
`27e57a2a60fc3795d739ffe754b2a2701d9cc2f9a58e896182bcfb68ffb7fd11`. Its
extracted `Spotify.dll` is Authenticode-valid from Spotify AB, ProductVersion
`1.3.10.2586`, 44,297,600 bytes, and SHA-256
`1828e414effc4a60a63c946fe304e2c208e7cfe499657fcfce52cc68c8b73a71`.

The independent PE audit found one executable-section match for each of the
six Soggfy capture patterns. Each match fell in a function within the expected
size range, and the source layout-spacing checks passed. The audit is a Python
implementation mirroring `native/spotify_hook_discovery.cpp`; the production
C++ scanner has not been directly invoked on this DLL. Playback-speed
constructor discovery fails, and the exact pinned decoder identity and RVA
checks do not match. This supports only a static capture candidate finding.
Keep 1.3.10 unsupported and fail-closed until the native scanner, ABI,
ownership, lifecycle, and live capture behavior have matching evidence. The
audit source and report are preserved at
`outputs/spotify-client-static-audit-20261201.py` and
`outputs/spotify-client-static-audit-20261201.json`.
