# Spotify client compatibility

Soggfy's private native hooks are build-sensitive. “The hook pattern matches”
is not enough to claim compatibility: a supported client needs exact-binary
identity, unique hook discovery, calling-convention/layout validation, capture
ownership and teardown coverage, and a live Soggfy trace. Playback-speed
support has a separate decoder ABI gate.

| Spotify Windows x64 build | Soggfy capture | Soggfy playback speed | Evidence / status |
| --- | --- | --- | --- |
| 1.3.1.234.g59d6bf59 | Pinned binary passes unique static capture-signature/function-boundary/layout checks; live capture ownership and teardown remain unverified | Supported only on this exact build | Spotify.dll identity rechecked November 30, 2026 (42,852,224 bytes; SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`). All six capture patterns were unique in executable sections and mapped to expected exception-table function ranges; layout gaps passed the code's consistency limits. Three playback-speed byte fingerprints and the decoder name matched. Static evidence does not prove hook ABI semantics or runtime playback attribution. Spotify was not running during the recheck; recent diagnostics have no active decoder calls. |
| 1.3.10.2586 | Unvalidated; do not claim support | Disabled; fails closed | Listed in Floggfy v1.4.2 upstream startup/hook test claims only. No exact binary or Soggfy runtime trace is present. |
| 1.3.11.2657 | Unvalidated; do not claim support | Disabled; fails closed | Floggfy v1.4.2 reports startup/hook checks only. The Spotify x64 full installer inspected November 30, 2026 reports ProductVersion `1.3.11.2657.gab535a3f4acc`, is Spotify AB Authenticode-signed, and has SHA-256 `d3bec6eb33e9216e755783f8a821d90d374172b5f322826110f84dc6614a97f8`. No client `Spotify.dll` or Soggfy runtime trace was obtained, so this does not validate compatibility. |
| 1.3.12.2778 | Unvalidated; do not claim support | Disabled; fails closed | Listed in Floggfy v1.4.2 upstream startup/hook test claims only. No exact binary or Soggfy runtime trace is present. |

### Local installer identity correction — November 30, 2026

The preserved directory outputs/spotify-1.3.12.2778-readonly/ is
misnamed: its only file, SpotifyFullSetupX64.exe, has Spotify AB Authenticode
status Valid, SHA-256
d3bec6eb33e9216e755783f8a821d90d374172b5f322826110f84dc6614a97f8, and
embedded ProductVersion 1.3.11.2657.gab535a3f4acc. This hash matches the
separate 1.3.11 installer evidence record. The installer was not executed and
no client Spotify.dll was extracted; this is not a 1.3.12 client binary or
Soggfy compatibility test. Preserve the directory as-is, but do not use its
name as version evidence.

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
runtime diagnostics still do not show active decoding. Exact newer-client
binaries remain unavailable, so this baseline audit does not enable Spotify
1.3.10, 1.3.11, or 1.3.12.

Floggfy's upstream v1.4.2 release notes mention the four builds above, but
those results do not transfer to Soggfy: Soggfy has its own hook patterns,
calling conventions, identity/session model and lifecycle. The latest supplied
Soggfy diagnostics ended at 2026-11-30 04:07:50 UTC with `playing=0`,
`ready=0`, `active=0` for all 4,106 media samples, zero decoder calls in 1,059
probes, and no usable Classic queue matches in 76 queries.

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
