# Floggfy v1.4.2 review — November 30, 2026

Reviewed the upstream release list, v1.4.2 release notes and tagged source at
commit `e6bd69dfc2cfedf70e5043d138a39d6ae16d49fa`. The release was published
November 29, 2026. It is newer than the v1.4.1 review recorded earlier in this
repository.

## Upstream changes relevant to Soggfy

- Release notes say one capture hook handles FLAC, Ogg Vorbis, AAC and MP3,
  retains prefetched data across track changes, and fixes an AAC end-of-playback
  rejection. The tagged source substantially rewrites `audio_history.cpp` and
  hook discovery.
- Release notes claim startup and hook attachment checks for Spotify
  1.2.97.270, 1.3.10.2586, 1.3.11.2657 and 1.3.12.2778. The 1.2.97 audio check
  used recorded-stream replay; launcher helper-process update coverage is
  partial. These tests are not Soggfy compatibility evidence.
- Update blocking is enabled/configured in the INI by default, with additional
  legacy ACL and URL-patch handling. Floggfy also adds opt-in Crashpad dump
  suppression. Those are independent product/policy behaviors and are not
  required capture fixes for Soggfy.

## Port decision

No production hook code from v1.4.2 is copied in this review. Its 75-file diff
includes broad changes to capture ownership, hook discovery, update blocking,
and startup loading. Soggfy already has strict Ogg/FLAC stream validation,
track-transition retention, playback-speed handling, Classic routing,
maintenance transactions and its own diagnostics. Replacing those boundaries
without exact 1.3.10–1.3.12 Spotify binaries and Soggfy runtime evidence could
weaken the safeguards that currently prevent cross-track, partial or stale
publication.

Source-level decisions:

- Floggfy v1.4.2's unified target is a decoded-output dispatcher discovered
  with layout checks and playback-pump ownership validation. It observes data
  after codec input has been consumed; Soggfy's current capture path hooks
  compressed decoder streams. The dispatcher is not a drop-in replacement for
  those hooks, and the upstream startup/attachment claims do not establish the
  callback ABI, stream ownership, transition isolation, or teardown behavior
  required to enable it in Soggfy.
- Keep the existing Soggfy capture and Classic implementation. The recent
  runtime trace includes 12 rejected incomplete Ogg streams, so strict rejection
  remains necessary. One publication across a following track transition is
  evidence of completion timing, not proof that all decoder pages belonged to
  the sampled playback instance.
- Keep playback speed restricted to Spotify 1.3.1.234.g59d6bf59. Regression
  assertions now explicitly require the Floggfy-tested 1.3.10.2586, 1.3.11.2657
  and 1.3.12.2778 builds to fail closed until Soggfy validates their decoder
  ABI.
- Do not add Floggfy update blocking or crash-dump suppression. Soggfy's
  established SpotX/update behavior and independent settings remain unchanged.
- Keep native MP3 publication and saved-recording metadata refresh disabled
  until identity, ownership, provenance, completeness, destination preservation
  and teardown have direct evidence.

The exact support boundary and required evidence are recorded in
[SPOTIFY_COMPATIBILITY.md](SPOTIFY_COMPATIBILITY.md). Live installation, PR
merge and official release remain separately gated.
