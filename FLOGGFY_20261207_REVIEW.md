# Floggfy v1.5.0 review — December 7, 2026

Reviewed the [official v1.5.0 release](https://github.com/Mainkill1/Floggfy/releases/tag/v1.5.0),
its [README](https://github.com/Mainkill1/Floggfy/blob/v1.5.0/README.md),
the [capture and correlation guide](https://github.com/Mainkill1/Floggfy/blob/21f51148ed8ca44e4380e20ea790c36846d6ba6c/docs/wiki/capture-and-correlation.md),
and native/tooling/spotify_hook_discovery.cpp at source commit
21f51148ed8ca44e4380e20ea790c36846d6ba6c.

## Relevant updates

- The release adds layout presets and playlist extraction, improves existing-recording
  lookup, revises diagnostics/database locations, adds hook-status alerts, strengthens
  update protection, and simplifies packaging.
- The v1.5.0 release notes list Spotify 1.3.9, 1.3.11, and 1.3.12 as tested. The
  README gives a broader development-test range of 1.2.97 and 1.3.9–1.3.12, then
  specifically identifies 1.3.12.2781 for live startup, FLAC capture, and
  playlist-extraction checks. The release notes do not identify exact patch builds
  for their three listed families. These statements describe Floggfy's tests only.
- The hook-discovery source checks mapped AMD64 image bounds, executable sections,
  runtime-function table bounds, signature uniqueness, and specific relationships
  between a decoded-output dispatcher and its playback-pump caller. It also checks
  expected call sites and span-accounting instructions before returning a target.

## Port decision

No production code is copied or enabled from v1.5.0. The discovery checks are a useful
reference for fail-closed validation, but they do not prove Soggfy's callback ABI,
playback-instance ownership, codec lifetime, transition isolation, or teardown. Soggfy
targets Spotify 1.3.1.234 for playback speed, and its exact-client audits already show
that the newer Spotify builds cannot be assumed compatible. Upstream test coverage is
not a substitute for running Soggfy's own scanner and runtime acceptance on each exact
client build.

Layout presets, playlist extraction, existing-file lookup, and diagnostic placement
remain separate product comparisons. Soggfy already has its Classic UI and M3U export;
those are not equivalent to every upstream workflow, and this review does not claim full
feature parity. Hook-status alerts and update protection should be considered only as
separate requirements with Soggfy-specific design and tests. Do not replace the current
capture hooks, relax strict incomplete-stream rejection, or enable newer Spotify clients
based on this upstream release.

The current acceptance evidence and exact supported-client boundary are recorded in
[MILESTONES.md](MILESTONES.md) and [SPOTIFY_COMPATIBILITY.md](SPOTIFY_COMPATIBILITY.md).
PR merge and official release remain separate gates.
