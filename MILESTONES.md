# Engineering milestones

## December 7 consumer diagnostics extension — awaiting CI and live validation

The latest local runtime logs show several listen_complete events while an
Ogg capture remained active, but no completed publication. The last decoder
probe at 12:03 UTC observed no decoder calls while playback was paused. This is
not fresh live-capture acceptance evidence.

native/audio_history.cpp now adds five-second worker counters for stale
capture epochs, queue-loss generations, Spotify client boundaries, filtered
callbacks, missing Ogg/FLAC stream starts, and Ogg parse, replay, rejection,
append, and EOS outcomes. The Windows-targeted source compile passes with
-Wall -Wextra -Werror, and git diff --check passes. Full PR CI and an active
playback run with the new counters are still required.

## December 7 CI run 387 — current PR head

PR #64 head 685974dea88ae2eca92a2d25aafef2aa5ae97a05 passed all four jobs in
[GitHub Actions run #387](https://github.com/wefalltomorrow/Soggfy/actions/runs/47799919406):
native regressions, two seeded ASan/UBSan campaigns, and Windows regression/build/package
checks. This commit changes documentation only. Run #386 remains the latest runtime-tested
build and the installed version.dll (2,403,668 bytes; SHA-256
400657B8CB368D8AA82D211EE9F5B2D99B33E2B54C9C669771C690CB80D7E611). Run #387 does not
add live Spotify acceptance evidence. The latest supplied live-log snapshot documented
below ends at 10:21 UTC; the local log files have since been modified, so no newer runtime
conclusion is claimed here. PR #64 remains open and unmerged; merge and official release
remain separate gates.

## Floggfy v1.5.0 Windows x64 target audit — December 7, 2026

Floggfy v1.5.0's release notes list Spotify 1.3.9, 1.3.11, and 1.3.12 as
tested. Its README gives a broader Windows x64 development-test range of 1.2.97
and 1.3.9 through 1.3.12, and names exact build 1.3.12.2781 for live startup,
FLAC capture, and playlist extraction. These are upstream-reported test targets,
not evidence of Soggfy compatibility. Soggfy's exact-build matrix is in
`SPOTIFY_COMPATIBILITY.md`: only 1.3.1.234 is supported; 1.3.10.2586 remains
an unsupported static capture candidate; 1.3.11.2657 and 1.3.12.2778 fail the
current static gates; 1.3.12.2781 has not been audited. Floggfy's release notes
do not identify exact patch builds for 1.3.9, 1.3.11, or 1.3.12; its README
names only 1.3.12.2781 for those specific live checks. The 1.3.12.2778 audit
cannot be used to claim 1.3.12.2781 support.

PR #64 runtime head b03eb919ba6b25413eee9d202dbdc1f3e1cefc9a passed all four
jobs in [CI run #386](https://github.com/wefalltomorrow/Soggfy/actions/runs/47777130556):
native regressions, two seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. The installed version.dll is 2,403,668 bytes
with SHA-256 400657B8CB368D8AA82D211EE9F5B2D99B33E2B54C9C669771C690CB80D7E611,
matching the run #386 package. Spotify remains at 1.3.1.234; this build is not
evidence of support for other Spotify versions.

Floggfy v1.5.0 names exact Spotify build 1.3.12.2781 for live checks, and the
user can update Spotify manually if that build is needed for Soggfy's audit.
The local candidate installer is a 1,024-byte zero-filled file with an invalid
Authenticode result and contains no client DLL. No Spotify update was performed.
Once the exact client is available, audit its identity and Soggfy's signatures,
ABI, ownership, teardown, and live behavior before claiming support.

## December 7 run 386 live acceptance — 10:21 UTC

The supplied logs span 08:31:41–10:21:12 UTC. Soggfy.log contains 72 capture
records, 71 playback-start records, 29 listen_complete events, and two explicit
failures, with no publication or finished events. The monitored Music/Spotify
output folder gained no files during this interval. These records do not
establish completed captures or successful publication.

At 09:40:26 UTC, a playback started; its first recorded Ogg BOS was at 09:41:54
and position 88.379 seconds of a 94.041-second playback. The next playback began
at 09:42:01, and the earlier playback has no listen_complete event. At
10:08:59 UTC, diagnostics sequence 416 and 417 both have flags=0x00 and share
a later context boundary; they are not EOS records for that earlier playback.
Skip Downloaded Tracks removes matching tracks from Spotify's upcoming queue;
it does not suppress capture of a track after playback starts, so it cannot
account for this missing completion/publication evidence.

The live DLL is the run #386 package DLL, verified by matching SHA-256 at the
installed path. Spotify remains 1.3.1.234. The current code has passed CI, but
live capture/publication remains unaccepted; playback ownership through
transitions, callback completion and synchronized teardown, exact active-instance
skip, and stalled-playback recovery remain open. PR #64 remains open and
unmerged; merge and official release are separate gates.

## December 7 run 384 verification and thirty-two completed live captures

PR #64 documentation head 90850fb882700e7a779ad1233dd055cb1df8e487 (parent
9ca39268f3ade4cfe99c47381a232e04c087a087) passed all four jobs in
[GitHub Actions run #384](https://github.com/wefalltomorrow/Soggfy/actions/runs/47766419896):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. Independent verification passed for Actions artifact
16037891114 (3,393,497 bytes; SHA-256
e4a8ea0dcec0e4a015fc93f530f5cec5bcc781679edf9aba380b07ad8471264c) and its
35-member Soggfy-v3.0.0-rc.88-Windows-x64.zip package (3,396,034 bytes; SHA-256
b2e3b188271a28093b1cc2e9e3dc5142943f2e950a7825f2622558d98ec22fae). ZIP integrity
and safe unique paths, all seven manifest hashes, validation-helper binding, AMD64 PE32+
metadata/imports, all 27 packaged source/text files against the exact head, embedded
Classic UI checks, and exact head/parent/change scope passed. Run #384 changed only
README.md and MILESTONES.md; the runtime code head remains
718a0570467a1980f62b9a0751dd25988659b91e. These checks establish package integrity and
provenance, not live Spotify acceptance.

Five more outputs each logged listen_complete, successful publication, and finished.
FFprobe independently confirmed MP3 audio at 44.1 kHz, stereo, 320 kbps, and embedded
PNG artwork for each:

| Capture | Duration | Bytes | SHA-256 |
|---|---:|---:|---|
| 28 | 389.863 s | 15,672,945 | B82749F6439DF0B9314AC6A1BDA900AAA83928C6808218E334B8638AFEADA31D |
| 29 | 199.342 s | 8,073,532 | 3E559CE3C653AE07D393E2FA13A7E6A73128B4F69DBDFF45D8B04E064801680B |
| 30 | 254.879 s | 10,333,602 | 49273CA16E548BBE898500B3765707E707BC83F013A9EB14FA76F68C85AC22B7 |
| 31 | 334.853 s | 13,487,638 | 0E6517E72C8D8EC23966232F131C05FD009DF3A8BB95108E8113A8B9B5166C76 |
| 32 | 196.375 s | 7,926,711 | 3316C72A9E0F3B3F3895E6A699832A17BB531DD447A874DB7D324175366A69B3 |

These bring this acceptance session to 32 complete published captures. They still do not
prove playback-instance ownership: several Ogg BOS/EOS records have different dynamic
call-context IDs. After these five publications, a later listen_complete was followed by
a stream-association failure about ten seconds later, with no publication. Diagnostics at
07:14:31 UTC showed active playback, exact identity, and decoder progress, but one sample
does not establish correct ownership across a transition.

Playback-instance attribution through track/ad/DJ/interstitial transitions, callback
completion and synchronized teardown across queued/running, cancellation, race, and failure
paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery
remain open. Native podcast MP3 publication and saved-recording metadata refresh remain
disabled pending adequate ownership and lifecycle evidence. PR #64 remains open and
unmerged; merge and official release remain separate gates.

## December 7 run 383 verification and twenty-seven completed live captures

PR #64 documentation head 9ca39268f3ade4cfe99c47381a232e04c087a087 (parent
b02b58410b4461a0e74aef77ee4cb8df4015c33a) passed all four jobs in
[GitHub Actions run #383](https://github.com/wefalltomorrow/Soggfy/actions/runs/47759456947):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. Independent verification passed for Actions artifact
16034557449 (3,392,338 bytes; SHA-256
6182492a0c304d93285e5fb2df7744130f987d461e3d8e56ce3a4e181733f010) and its
35-member Soggfy-v3.0.0-rc.88-Windows-x64.zip package (3,394,836 bytes; SHA-256
0a6defa4011b582cc28c6b3d895d533988fc5b0581e31455921f926be5e1c9de). ZIP integrity
and safe unique paths, all seven manifest hashes, validation-helper binding, AMD64 PE32+
metadata/imports, all 27 packaged source/text files against the exact head, embedded
Classic UI checks, and exact head/parent/change scope passed. Run #383 changes only
README.md and MILESTONES.md; the runtime code head remains
718a0570467a1980f62b9a0751dd25988659b91e. The installed version.dll SHA-256 is
d3c820158a7f817a8785c40d1d739ce168394454537b67ca66d425b50ec11c0c.

Since the previous ledger count of 19, eight more tracks each logged listen_complete,
successful publication, and finished. FFprobe confirmed MP3 audio at 44.1 kHz, stereo,
320 kbps, with PNG artwork for every output:

| Track | Duration | Bytes | SHA-256 |
|---|---:|---:|---|
| Nirvana — “The Man Who Sold The World - Live” | 261.093333 s | 10,548,767 | 355868D26E6AB09B4722E008D0FC3FAB2191ADE8DF7774DA0856FF79D39B64FD |
| Adventure Club — “Save Me - feat. Adara” | 171.421315 s | 6,994,780 | 43463CC2F86DAD44A26526ED346D9FD0C8E139AF185682329593792377B8E925 |
| Pink Floyd — “Time” | 422.853333 s | 16,941,104 | 6F5C92811FE47AA0930490DF29F564DDCD98219A96377429D1A64BB165E1F4AE |
| Kaskade — “Atmosphere” | 231.427483 s | 9,369,176 | 134DDF922B9E5B122EF1D07A1A19D4E489F19BD05328122E8C9BBD995D7CE09E |
| 50 Cent — “Wanksta” | 219.400000 s | 8,909,956 | 268C3330D82A655304EE5702E6E2C918CC8B3DAF888D856613BB508D04B6183F |
| Skrillex — “Ease My Mind (feat. Niki and the Dove)” | 302.520000 s | 12,203,683 | F2717EF1E7DD567ABDD2F215A75246788A42D015F8A8789761348AB3B17DE98B |
| Audioslave — “Show Me How to Live” | 277.840000 s | 11,218,926 | 0B131ECCAC55B2F0546AEC5C9B1562DDFB0E5CC4499B5E65A72AE9B7383D83FF |
| ILS — “Angels” | 325.706667 s | 13,150,741 | 27A96BF816B314F8A4D60443DFEB03AA6D609BC4B1695A2447305AF022A58E2D |

These bring this acceptance session to 27 complete published captures. Several Ogg BOS/EOS
records still have different dynamic call-context IDs, so these files do not prove
playback-instance ownership. “Rapture - Alex K Reworx Edit” reached Ogg EOS but had no
matching completion or publication before the next track. “Summer Love” was rejected at
sequence 18 while sequence 3 was expected (three pages, 5,931 bytes); a later BOS had no
matching EOS or completed publication before the track changed. At 06:45:12 UTC, diagnostics
showed Paul van Dyk — “Nothing But You - CIrrus Mix” at 208.242 s of 389.863 s with exact
identity, active playback, and decoder progress; it was still in progress and is not included
in the count.

Playback-instance attribution through track/ad/DJ/interstitial transitions, callback
completion and synchronized teardown across queued/running, cancellation, race, and failure
paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery
remain open. Native podcast MP3 publication and saved-recording metadata refresh remain
disabled pending adequate ownership and lifecycle evidence. PR #64 remains open and
unmerged; merge and official release remain separate gates.

## December 7 run 382 verification and nineteen completed live captures

PR #64 documentation head b02b58410b4461a0e74aef77ee4cb8df4015c33a (parent
270a6a4b3ae9caa68e2c75d31cd03831fa0f8484) passed all four jobs in
[GitHub Actions run #382](https://github.com/wefalltomorrow/Soggfy/actions/runs/47756073225):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. Independent verification passed for Actions artifact
16032388058 (3,391,301 bytes; SHA-256
43f8a08802d0942a311f13b3d4388be35541fb3664b2009092e6928bec73473d) and its
35-member RC88 package (3,393,759 bytes; SHA-256
42bb831f60b0ca1f78730163d086c91a4156e61d254cf24cf38180a1ba43c027). Checks covered
ZIP integrity and safe unique paths, seven manifest hashes, validation-helper binding,
AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head,
and the embedded Classic UI behavior. The head changes documentation only; runtime code
remains at 718a0570467a1980f62b9a0751dd25988659b91e. The independent verifier and
machine-readable evidence remain untracked under outputs/ and are not part of this PR.

From 05:13:59 through 05:47:59 UTC, seven more tracks logged listen_complete, successful
MP3 publication, and finished. FFprobe confirmed MP3 audio at 44.1 kHz, stereo, 320 kbps,
with embedded PNG artwork for each local output:

| Track | Duration | Bytes | SHA-256 |
|---|---:|---:|---|
| Pink Floyd — “Another Brick in the Wall, Pt. 2” | 238.946667 s | 9,615,880 | 2A857399A21A33669E1C7D8F946CFEAAEADC7333F7555570A2B2788F75BD8037 |
| Tristam — “I Remember” | 236.741474 s | 9,507,862 | 338F1A7FFD296B88112CDCDDA7B9152D5F491CE7CF5FA7F6BA83A8AAA6601248 |
| Adventure Club — “Fade - feat. Zak Waters” | 207.743129 s | 8,447,577 | 52710B63DBE5BD15A0F1FE364DAAD5D79CD181252DA8AD7B29997E4401B52FCE |
| Sneaky Sound System — “UFO” | 269.200000 s | 10,891,356 | AA47845EEE39AB50B7A9AB50F95FED971EB5D7289B0F2F7F9E388A78AA5EC890 |
| Art vs Science — “Magic Fountain” | 282.346667 s | 11,366,126 | D4EA9B7E98F1E6088C33BC462F9A7A0EA13D53D3D54AF8A90DAFEF3869B91A04 |
| Alex K — “Broken Bones - Klub Edit” | 292.524989 s | 11,758,616 | 16F85F1CA2AE3AD746F265B5E384E81FCAB7382CD5F290BB0BD37232B72C55F6 |
| Feed Me — “Strange Behaviour” | 294.912517 s | 11,932,240 | 388DB6BB164BAB91245A46C7AF624ACB5EF9C4F62A97D5D198B6066F17DF0220 |

These bring this acceptance session to 19 complete published captures. Several Ogg BOS/EOS
records still have different dynamic call-context IDs, so the complete files do not prove
capture ownership by Spotify playback instance. “Fallin’” had an Ogg EOS at 05:28:52 UTC,
but no matching listen_complete, publication, or finished record before the next track
started at 05:28:54 UTC; it remains a failed/incomplete case and does not count toward the
19. At 05:49:39 UTC, diagnostics for Nirvana — “The Man Who Sold The World - Live” showed
exact_identity=1, eligible=1, active capture, and decoder progress; it was still playing
and is not counted as complete at that sample.

The remaining live gates are playback-instance attribution through track/ad/DJ/interstitial
transitions; callback completion and synchronized teardown across queued/running,
cancellation, race, and failure paths; exact active-instance current-track skip; and
end-to-end stalled-playback recovery. Native podcast MP3 publication and saved-recording
metadata refresh remain disabled pending adequate ownership and lifecycle evidence. PR #64
remains open and unmerged; merge and official release remain separate gates.

## December 7 run 381 verification and twelve verified live captures

Documentation-only PR head 270a6a4b3ae9caa68e2c75d31cd03831fa0f8484 passed all four jobs in [GitHub Actions run #381](https://github.com/wefalltomorrow/Soggfy/actions/runs/47753268900): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. Independently downloaded artifact 16031522598 is 3,390,155 bytes (SHA-256 B80540E31CC5858D3C627172C7E1057702EED4DC18622BEA0D09FF0F1571F9A7); its 35-member RC88 package is 3,392,547 bytes (SHA-256 906771AAABEFFD5C2F39D724D52C98E7C65A4EF7D0A978CA691D196BAA277068). Both packaged DLLs have SHA-256 D3C820158A7F817A8785C40D1D739CE168394454537B67CA66D425B50EC11C0C, matching the installed VERSION.dll and the module loaded by all seven running Spotify processes. Runtime code remains unchanged from head 718a0570467a1980f62b9a0751dd25988659b91e.

Between 04:58:41 and 05:14:02 UTC, five more tracks logged listen_complete, successful MP3 publication, and finished. Each local MP3 was independently inspected with FFprobe (MP3, 44.1 kHz, stereo, 320 kbps) and SHA-256 hashed:

| Track | Duration | Bytes | SHA-256 |
|---|---:|---:|---|
| Lynyrd Skynyrd — “Simple Man” | 356.626667 s | 14,397,658 | 742F910C8610C938C9B14A79E8422312A8C79214CE7545886261B98C6AD41EBB |
| Alex K — “If You Were Mine” | 256.520000 s | 10,347,442 | 09FB4B7B7CA17CAE1931E4A0111F35E865AF3DFBE7EC75AB490C8FCDFC0A8682 |
| CIRRUS — “Back On A Mission” | 217.760000 s | 8,820,254 | 6D493931E3C412DD8038E0F7B5954DD1B4FDBCE864EB4407C818B72958FF9F2D |
| Beyoncé — “Sweet Dreams” | 207.480000 s | 8,399,884 | B7C252289AA995213498707176B817369FBE053DD7C4F51D6567D2E36D5AD89B |
| 3 Doors Down — “Kryptonite” | 233.933333 s | 9,478,215 | D264FD23BCD2FDC96AD140416E1BD0374BFB280415B6AEC1064979495E9FCD05 |

These five bring the observed total to twelve completed and published captures, including the seven listed below. The newer captures also continue to show differing Ogg BOS/EOS context IDs; decoder_context.h defines these as dynamic call contexts, not stable Spotify playback-instance identifiers. At 05:15 UTC a refreshed Spotify view and diagnostic both showed Pink Floyd — “Another Brick in the Wall, Pt. 2”; an earlier accessibility snapshot had still shown the previous track. This confirms that UI observations can lag a track change, but does not settle capture ownership.

## December 7 run 380 package verification and live capture batch

PR #64 runtime head 718a0570467a1980f62b9a0751dd25988659b91e passed all four jobs in [GitHub Actions run #380](https://github.com/wefalltomorrow/Soggfy/actions/runs/47745083287): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. Independent verification passed for Actions artifact 16028491344 (3,388,923 bytes; SHA-256 fbdbc1aa7e7ce551dcb60a6f810c2449fe42bbbaebe1aaf13b9aa3b98d7c5855) and the 35-member RC88 package (3,391,285 bytes; SHA-256 6f49f027937d67adf07e55d8629174dc454437c43fc4bba368c58c93445e6f39). The package DLL, installed DLL, and module loaded by all seven Spotify processes match at SHA-256 d3c820158a7f817a8785c40d1d739ce168394454537b67ca66d425b50ec11c0c. Spotify reports Windows x64 client version 1.3.1.234. The PR remains open and unmerged; no official release was created.

From 04:27:29 through 04:52:48 UTC, the activity log records seven listen_complete events followed by successful MP3 publication: Kings of Leon — “Use Somebody” (230.760 s), Alex K — “Happiness” (190.027 s), Gorillaz — “Clint Eastwood” (340.920 s), PNAU — “Go Bang” (189.093 s), Jay Rock — “Hood Gone Love It (feat. Kendrick Lamar)” (245.467 s), Adventure Club — “Need Your Heart (feat. Kai)” (241.568 s), and The Presets — “I Go Hard, I Go Home” (304.133 s). FFprobe independently confirms each output is MP3, 44.1 kHz stereo, 320 kbps, with a duration matching its completed media timeline. This is repeated full-output and format evidence, not proof of complete playback-instance ownership: several captures have different Ogg BOS and EOS context IDs. For example, “Use Somebody” has BOS context 1b2170f8 and EOS context 10a7eb18; “I Go Hard, I Go Home” has BOS 1df38f78 and EOS 10a7eb18.

The Spotify process remained responsive. At 04:53:39 UTC, the window title was “Lynyrd Skynyrd — Simple Man”; Soggfy diagnostics sampled the same track at 55.826/356.626 seconds with exact_identity=1, active capture eligibility, and ongoing decoder progress. The Spotify accessibility player bar nevertheless still reported “Go Bang” at 2:38 of 3:09. This establishes an inconsistent UI view while the window title, Soggfy identity, and decoder progress agree on the new track. Do not use the stale player-bar label as a capture identity oracle; retain this UI discrepancy and the BOS/EOS context changes as open evidence until an independent instance-bound check resolves them.

“Disarm You (feat. Ilsey)” was rejected after sequence 16 followed expected sequence 3 (three Ogg pages, 5,917 bytes). No partial file was published; strict gap rejection remains appropriate. The Classic Generate M3U save-dialog export (25 local entries), downloaded-track skip for one exact Spotify recording, and decoder smoke checks after track changes and restart are accepted from prior runs.

Still open: ownership and capture attribution through ad/DJ/interstitial transitions; callback completion and synchronized teardown across queued/running, cancellation, race, and failure paths; exact active-instance current-track skip; and end-to-end stalled-playback recovery. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending stronger ownership, provenance, completeness, preservation, and lifecycle evidence. CI and package checks do not close these live gates.

## December 7 run 378 verification and live capture ownership evidence

PR #64 head `5fbeab6e72ae54e5983beacf2a46b721229e7a34` (documentation-only, parent
`09c24fee21d3dacae08e8f708546d26d1636c184`) passed all four jobs in
[GitHub Actions run #378](https://github.com/wefalltomorrow/Soggfy/actions/runs/47631241711):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. Independent verification passed for artifact 15979939595
(3,388,578 bytes; SHA-256
`0724c51aad60ef1dd4094a30640923656ba6afdcd8744092f4d2b3a2aeecdcff`) and the 35-member
RC88 package (3,390,938 bytes; SHA-256
`29f6dc7233516e4c889a303bb0ea6c804a6450f09df2f0ebd8aef20ea9c434a7`). The package
`version.dll`, installed DLL, and module loaded by all seven running Spotify processes
match at SHA-256
`08EAF85B58EB2342336E78E085DA32BFB2450124FCFDB382F4F9E63B0E5C8A28`. Run #378 changes
documentation only and therefore adds no new runtime code.

The December 7 activity log records Pink Floyd — “Wish You Were Here” starting at
03:23:08 UTC and Amen — “Lover - Found An Angel Club Mix” starting at 03:28:47 UTC.
The capture log has an Ogg BOS for “Gold (feat. Yuna)” at 03:23:01 on context `15207998`,
a “Wish You Were Here” BOS at 03:28:40 on context `9f65fb8`, and an EOS at 03:28:44 on
context `15207998` with 1,505 pages, 6,401,064 bytes, and 338.466667 seconds of stream
duration. The EOS line labels the current media as Pink Floyd at position 336.692/338.466
seconds, but that label is sampled at finalization; it does not prove which playback
instance owns the complete stream. No matching Pink Floyd `listen_complete`, publication,
or `finished` record follows. This is unresolved live evidence of stream/playback ownership
and completion association, not a confirmed saved capture. Do not infer completion from Ogg
EOS alone or relax near-end completion thresholds without stronger instance-bound evidence.

The run #378 CI and package checks pass, but the live acceptance gap remains. PR #64 stays
open and unmerged; merge and official release remain separate gates.

## December 6 run 377 verification and live completion evidence

PR #64 code head `09c24fee21d3dacae08e8f708546d26d1636c184` (parent
`f92ac2962b5bc2c14040bb8a91c0196ed1adfa0a`) passed all four jobs in
[GitHub Actions run #377](https://github.com/wefalltomorrow/Soggfy/actions/runs/47627210564):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. The native CI validates the focused paused-near-end
completion regression. Independent verification passed for Actions artifact 15977814721
(3,387,911 bytes; SHA-256
`99D5AE5E4933DD92B451992EC263EA1DDB480336274BAD8C504934B50CEF93AF`) and its 35-member
RC88 package (3,390,293 bytes; SHA-256
`76687753E6D9A41BD02F6C112EAA6BACB4F0C2DE2C0D6EDF6B9236B97E93D8C4`). The packaged
`version.dll` matches the installed run #377 DLL (SHA-256
`08EAF85B58EB2342336E78E085DA32BFB2450124FCFDB382F4F9E63B0E5C8A28`).

The December 6 diagnostics record `skipDownloaded=1`. The queue handler examines Spotify's
upcoming `nextUp` entries and removes an entry only after its downloaded status is known to
be `DONE`; it does not disable completion handling for the current song. If a downloaded
track is removed before it starts, no capture is expected for that skipped track. That does
not explain the current-song case in this log: Alex K — “Promised Land — K's Tribute to Wayne
Edit” started at 08:08:26 UTC and produced a complete 215.492789-second Ogg stream (1,021
pages; 4,292,004 bytes), but no matching `listen_complete` or publication record followed.
Audioslave — “Like a Stone” then completed at 08:16:58 and published at 08:17:02 UTC. This
shows an unresolved completion-reporting gap despite a complete Ogg stream; these logs do not
establish its cause.

The log totals at the latest check are 17 `listen_complete`, 16 `publish_done`, 16
`finished`, and 2 `failed` records. Diagnostics through 08:58:18 UTC show Adventure Club —
“Gold (feat. Yuna)” paused at 2.512 seconds (`playing=0`, `eligible=0`), with no decoder
calls or active/ready/saved capture. These entries establish some successful capture and
publication, one unresolved missing completion, and an inactive paused snapshot; they do not
establish consistent live acceptance. PR #64 remains open and unmerged, and run #377 is not
an official release.

## December 6 paused-track completion regression

The December 6 live logs show that Skip Downloaded Tracks was enabled, but it does not
explain the two missing completion records. The queue handler reads Spotify's upcoming
`nextUp` entries and removes only tracks whose library status is `DONE`; it does not stop
capture for the current song. Wild Ones and Time Adventure both started normally and each
produced Ogg end-of-stream data. Their playback diagnostics then showed a near-end paused
position that lagged the reported duration, and neither received `listen_complete`. By
contrast, Jessica Curry — “Finding the Pattern…” completed and published at 07:21:42–07:21:46
UTC with the same setting enabled.

The listener fix now retains the initial paused sample and its projected endpoint, and can
confirm a natural end on the next track identity when the projected endpoint is close or a
bounded paused-timeline advance supplies the missing evidence. The two regression fixtures
use the observed Wild Ones and Time Adventure positions; the existing stable, unchanged
778 ms-short case remains incomplete. The focused C++ test could not run locally in this Windows
checkout because no C++ compiler is installed. The exact PR head subsequently passed native
regressions in CI run #377 above.

Alesso’s late Ogg BOS with no stream association remains a separate open issue. PR #64 remains
open and unmerged, and no official release has been made from this change.

## December 6 run 374 verification and refreshed live status

Exact PR #64 head `70a7bba7c297ab2baa8efaf449ae2d3c604960e4` (parent
`942af13f2ba265f639d9c4d09e42b9ace42522aa`) passed all four jobs in
[GitHub Actions run #374](https://github.com/wefalltomorrow/Soggfy/actions/runs/47533379059):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15938513853 (3,385,656 bytes; SHA-256
`12cb87bb698c12c071b71d6d13b42a04db3c7a59147362f226c1aa92b78c3a71`) and its 35-member
RC88 package (3,388,145 bytes; SHA-256
`6e413f1d9188a1759a111967d4eefa29bd1c79fe793076a3926ff60c1c968286`). ZIP integrity and
safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+
metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic
UI behavior, and exact head/parent/change scope passed. Evidence is retained in
`outputs/verify_run374_independent.py` and `outputs/Soggfy-run374-package-evidence.json`.

The package contains the same `version.dll` as the installed candidate (SHA-256
`edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16`). A fresh read-only
check confirmed this file is loaded from Spotify's folder in all seven running Spotify
processes. The run #374 documentation-only head therefore has no different runtime DLL to
install.

The latest local diagnostics activity is 2026-12-05 15:13:23 UTC. It identifies Chicane —
“Saltwater” paused at 2.512 seconds (`playing=0`, `eligible=0`). The 15:13:21 status reports
zero decoder calls/pages and zero active, ready, heard, or saved capture; the 15:13:22 decoder
probe reports no calls and `inflight=0`. `Soggfy.log` is unchanged since its 11:22:55 UTC
configuration record. The Mirage Ogg sequence was rejected; Ten Seconds Before Sunrise and
Saltwater reached Ogg end-of-stream without matching listen-completion/publication records.
These logs do not establish a fresh end-to-end capture.

Previously accepted runtime checks remain the Classic Generate M3U save-dialog export,
downloaded-track skip for one exact Spotify recording, and decoder smoke checks after track
changes and restart. Playback-instance ownership and capture attribution across track/ad/DJ/
interstitial transitions, callback completion and synchronized teardown across queued/running,
cancellation, race, and failure paths, exact active-instance current-track skip, and end-to-end
stalled-playback recovery remain open. Native podcast MP3 publication and saved-recording
metadata refresh remain disabled pending adequate ownership, provenance, completeness,
preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official
release remain separate gates.

## December 5 run 373 exact-head verification and live snapshot

Exact PR #64 head `942af13f2ba265f639d9c4d09e42b9ace42522aa` (parent
`e8a56051484580cfceb7a980de272ab0afd0d9d2`) passed all four jobs in
[GitHub Actions run #373](https://github.com/wefalltomorrow/Soggfy/actions/runs/47529598865):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15937471065 (3,385,309 bytes; SHA-256
`766b27930c19f143a0ddf4f9e4e6ee0009ba3218fa525c22fb048474701bc08a`) and its 35-member
RC88 package (3,387,816 bytes; SHA-256
`7d53a9aee82eb99901b10995d164094a77cef950dbea57619a648f3dbdc459ef`). ZIP integrity and
safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+
metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic
UI behavior, and exact head/parent/change scope passed. Evidence is retained in
`outputs/verify_run373_independent.py` and `outputs/Soggfy-run373-package-evidence.json`.

The packaged `version.dll` SHA-256 is
`edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16`, matching the installed
file and the module loaded from Spotify's folder in all seven running Spotify processes.
This documentation-only update contains no different runtime DLL to install.

A read-only diagnostics snapshot at 2026-12-05 14:18:31 UTC shows Chicane — “Saltwater”
paused at 2.512 seconds (`playing=0`, `eligible=0`), with no decoder calls, active/ready/saved
capture, or callbacks in flight. `Soggfy.log` remains unchanged since its 11:22:55 UTC
configuration record; earlier relevant Mirage, Ten Seconds Before Sunrise, and Saltwater Ogg
streams have no matching listen-completion/publication records. The logs do not establish a
fresh end-to-end capture.

Previously accepted runtime checks remain the Classic Generate M3U save-dialog export,
downloaded-track skip for one exact Spotify recording, and decoder smoke checks after track
changes and restart. Playback-instance ownership and capture attribution across track/ad/DJ/
interstitial transitions, callback completion and synchronized teardown across queued/running,
cancellation, race, and failure paths, exact active-instance current-track skip, and end-to-end
stalled-playback recovery remain open. Native podcast MP3 publication and saved-recording
metadata refresh remain disabled pending adequate ownership, provenance, completeness,
preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official
release remain separate gates.

## December 5 run 372 exact-head verification and current live evidence

Exact PR #64 head `e8a56051484580cfceb7a980de272ab0afd0d9d2` (parent
`d996fde72acccda1de6f22777c04ffee72dddd0a`) passed all four jobs in
[GitHub Actions run #372](https://github.com/wefalltomorrow/Soggfy/actions/runs/47524832340):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15934984050 (3,384,619 bytes; SHA-256
`8d6dcba4692303895c0d66816b571b9cb58598137835cb2a27a67228b6b8de29`) and its 35-member
RC88 package (3,387,161 bytes; SHA-256
`ef6807a9f39fc6536493c921ce393120f447d86fed4777f2ca5595dabe1dc7fe`). ZIP integrity and
safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+
metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic
UI behavior, and exact head/parent/change scope passed. Evidence is retained in
`outputs/verify_run372_independent.py` and `outputs/Soggfy-run372-package-evidence.json`.

The run #372 head changes only `README.md` and `MILESTONES.md` relative to run #371. The
packaged `version.dll` SHA-256 is
`edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16`, matching the installed
file at `C:\Users\Shimon\AppData\Roaming\Spotify\version.dll`; read-only module
inspection confirmed it is loaded from the Spotify folder in all seven running Spotify
processes. This documentation-only update contains no different runtime DLL to install.

The latest `Soggfy-diagnostics.log` entry is 2026-12-05 14:04:25 UTC and still identifies
Chicane — Saltwater paused at 2.512 seconds (`playing=0`, `eligible=0`), with no decoder calls,
active/ready/saved capture, or callbacks in flight. `Soggfy.log` has no newer listen-completion
or publication evidence for the December 5 Mirage, Ten Seconds Before Sunrise, or Saltwater
streams that ended in Ogg; their corresponding completion/publication records are absent. The
logs therefore do not establish a fresh end-to-end capture.

Previously accepted runtime checks remain the Classic Generate M3U save-dialog export,
downloaded-track skip for one exact Spotify recording, and decoder smoke checks after track
changes and restart. Playback-instance ownership and capture attribution across track/ad/DJ/
interstitial transitions, callback completion and synchronized teardown across queued/running,
cancellation, race, and failure paths, exact active-instance current-track skip, and end-to-end
stalled-playback recovery remain open. Native podcast MP3 publication and saved-recording
metadata refresh remain disabled pending adequate ownership, provenance, completeness,
preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official
release remain separate gates.

## December 5 run 369 exact-head verification and latest live evidence

PR #64 code candidate 392de6027c6a97c4326e39c3961290d912343454 (parent
5de1a626da2ba82b52ad58f3d66037ca4f895983) passed all four jobs in
[GitHub Actions run #369](https://github.com/wefalltomorrow/Soggfy/actions/runs/47511736234):
native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.
Artifact 15930260166 is 3,383,295 bytes (SHA-256
ba69c3b9448fd987471cb94fd3206dc1e0a2afd4552073265921b6ecd964fb75). Its
35-member RC88 package is 3,385,843 bytes (SHA-256
139ece76dfbdd796c879aa279046353f86fa06e5f8e1f40d64d4f4e89836a6d8).

Independent verification passed ZIP integrity and safe unique paths, all seven manifest hashes,
validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files
against the exact head, embedded Classic UI checks, and exact head/parent/change scope. The
verifier and report are outputs/verify_run369_independent.py and
outputs/Soggfy-run369-package-evidence.json. The installed run #369 DLL hash is
edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16; read-only module
inspection confirmed it loaded from the Spotify folder in all seven running Spotify processes.
The replaced run #364 DLL remains preserved at
version.dll.soggfy-before-run369-20261205 (SHA-256
27eb34a824441f93f37335475c1ae3e9ec572e9757764cebeaa9f89103bacf3e).

Diagnostics through 2026-12-05 11:35:03 UTC show Chicane — Saltwater paused at 2.512 seconds
(playing=0, eligible=0), with no decoder calls, active or saved capture, or callbacks in flight.
Earlier logs record a rejected Mirage Ogg page-sequence gap and Ogg end-of-stream for Ten Seconds
Before Sunrise and Saltwater, without matching listen-completion or publication records. The
run #369 restart verifies installation and startup; it does not establish fresh playback capture
or publication.

Playback-instance ownership and capture attribution across track/ad/DJ/interstitial transitions,
callback completion and synchronized teardown across queued/running, cancellation, race and
failure paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery
remain open. Native podcast MP3 publication and saved-recording metadata refresh remain disabled
pending adequate ownership, provenance, completeness, preservation and lifecycle evidence. Previously
accepted Classic M3U save-dialog and exact-recording skip checks remain as recorded below. PR #64
remains open and unmerged; merge and official release remain separate gates.

## December 5 run 367 exact-head verification and latest live evidence

PR #64 head `a01e12b3c5edde36f2fe318e1b65e5a6553214e7` (parent
`0a5e474967c1d6daa585abc20f466b58d26915bd`) passed all four jobs in
[GitHub Actions run #367](https://github.com/wefalltomorrow/Soggfy/actions/runs/47505619626):
native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.
Artifact 15927516026 is 3,383,665 bytes (SHA-256
`45afcbce2eadef6d32f4665883fac648e15c0fbc816d563921e87cc1311d416a`). Its
35-member RC88 package is 3,385,970 bytes (SHA-256
`672eda7e94687ba1684d128dfc6dd15fe97b8211572bd028e758d6ad9dd13c02`). Independent
checks passed for ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker
binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head,
embedded Classic UI checks, and exact head/parent/change scope. The DLL hash is unchanged from
run #364 and is already installed; this documentation-only head requires no new runtime binary.

The latest local diagnostics end at 2026-12-05 10:17:45 UTC. Saltwater remains paused at
2.512 seconds (`playing=0`, `eligible=0`), with no decoder calls, active or saved capture,
or callbacks in flight. The earlier Mirage Ogg sequence-gap rejection and Ogg end-of-stream
records for Ten Seconds Before Sunrise and Saltwater still have no corresponding listen completion
or publication evidence. These records do not establish fresh end-to-end capture acceptance.

Previously accepted Classic M3U save-dialog and exact-recording skip checks remain as recorded
below. Playback-instance ownership and attribution across track/ad/DJ/interstitial transitions,
callback drain and synchronized shutdown, exact active-instance skip, and stalled-playback recovery
remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 5 run 366 exact-head verification and latest live evidence

PR #64 documentation-only head `0a5e474967c1d6daa585abc20f466b58d26915bd`
(parent `c13badc5010e21fc5f6938117afca3b8387c02df`; code candidate
`b1a054c1c790d22c52c33b242657ffc867f5c7ca`) passed all four jobs in
[GitHub Actions run #366](https://github.com/wefalltomorrow/Soggfy/actions/runs/47502788315):
native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.
Artifact 15925777758 is 3,383,116 bytes (SHA-256
`edf9c62eef3598cba27654a31ddf4c5573a70de165d16a7f28cd7ec830eb757e`). Its
35-member RC88 package is 3,385,431 bytes (SHA-256
`8064d7b5f1a036b9347c32ce17f7f11730226c869906733e2df9ffa2887790e7`). Independent
checks passed for both ZIPs, package path safety and uniqueness, all seven manifest hashes,
matching runtime/launcher DLLs, and packaged README/MILESTONES content against this exact
head after Windows line-ending normalization. GitHub's Windows job also passed PE metadata
and release-hash checks. The package DLL remains SHA-256
`27eb34a824441f93f37335475c1ae3e9ec572e9757764cebeaa9f89103bacf3e`, unchanged from
run #364 and the installed build; this documentation commit contains no runtime code change.

The latest local diagnostics end at 2026-12-05 09:16:51 UTC. They still show Chicane —
Saltwater paused at 2.512 seconds (`playing=0`, `eligible=0`), with no decoder calls, no
active or saved capture, and zero callbacks in flight. `Soggfy.log` shows Ogg end-of-stream
for Tiësto — Ten Seconds Before Sunrise and Saltwater, but no matching `listen_complete` or
`publish_done` entries and no corresponding output files. The Mirage sequence-gap rejection
also remains recorded. These logs do not establish fresh end-to-end publication. The cause
of the missing completions/publications remains unproven.

Playback-instance ownership and attribution across track/ad/DJ/interstitial transitions,
callback drain and synchronized shutdown, exact active-instance skip, and stalled-playback
recovery remain open. Previously accepted Classic M3U save-dialog and exact-recording skip
checks remain as recorded below. PR #64 remains open and unmerged; merge and official release
remain separate gates.

## December 5 run 365 exact-head verification and live acceptance

PR #64 documentation snapshot `c13badc5010e21fc5f6938117afca3b8387c02df`
(parent code candidate `b1a054c1c790d22c52c33b242657ffc867f5c7ca`) passed all four
jobs in [GitHub Actions run #365](https://github.com/wefalltomorrow/Soggfy/actions/runs/47476973374): native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.

Independent verification passed for artifact 15915486407: the outer archive is
3,382,154 bytes (SHA-256 `8e04c8eea7a7b1d11b5ec7d76f6b11e849de3961ad9ffb0a357090a239135ce1`);
the 35-member RC88 package is 3,384,497 bytes (SHA-256
`a53fe751cf89235f3a2edc12e2829f8ae4ddfadc70ef273328e50679df06fbff`). The audit
checked ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker
binding, AMD64 PE32+ metadata/imports, 27 packaged source/text files against the exact
code candidate, and embedded Classic UI behavior. The verifier and report are
`outputs/verify_run365_independent.py` and `outputs/Soggfy-run365-package-evidence.json`.

Run #365 changed only README and milestone documentation; its `version.dll` is the same
binary as run #364. The installed DLL SHA-256 is `27eb34a824441f93f37335475c1ae3e9ec572e9757764cebeaa9f89103bacf3e`, matching the package, and read-only module inspection found it loaded from the Spotify directory in all seven running Spotify processes. This confirms which build is running; it does not provide a new runtime code change.

The supplied December 5 logs do not establish a successful fresh publication. At 04:17 UTC,
Ticon — Mirage was rejected after Ogg page sequence 13 arrived while sequence 3 was expected.
Tiësto — Ten Seconds Before Sunrise and Chicane — Saltwater later reached Ogg end-of-stream,
but neither has a `listen_complete` or `publish_done` event, and no matching output file was
found. Diagnostics through 08:50 UTC show Saltwater paused at 2.512 seconds with no decoder
calls, active capture, saved capture, or callbacks in flight. Treat these as decoder smoke
evidence only, not accepted end-to-end captures. The precise reason each completed stream was
not published remains unproven.

Playback-instance ownership and attribution across track/ad/DJ/interstitial transitions,
callback drain and synchronized shutdown, exact active-instance skip, and stalled-playback
recovery remain open. Previously accepted Classic M3U save-dialog and exact-recording skip
checks remain as recorded below. PR #64 remains open and unmerged; merge and official release
remain separate gates.

## December 4 run 362 exact-head verification

PR #64 head `ee33fff40a394fc7ca731bb75098515ef990e812` (parent
`92cc3ea96719549ffed7b9cc6ce183bb6f8c0ed8`) passed all four jobs in
[GitHub Actions run #362](https://github.com/wefalltomorrow/Soggfy/actions/runs/47336801788): native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.

Independent verification of Actions artifact 15843966492 passed: the outer
archive is 3,380,510 bytes with SHA-256
`41e4dd57845c414c93fa82064c754c4a43255c076e4c39256aabefb3fb657559`; the
35-member RC88 package is 3,382,935 bytes with SHA-256
`224db353b8219d8cdef68c61fe21f041df0304b7e6ffe9560031667b9efd12f0`. The
audit checked ZIP integrity and safe unique paths, all seven manifest hashes,
validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged
source/text files against the exact PR head, and the embedded Classic UI fixes.
The reusable verifier and machine-readable report are
`outputs/verify_run362_independent.py` and
`outputs/Soggfy-run362-package-evidence.json`; the outer artifact and inner
package are retained under `outputs/`.

Spotify still has the older run #353 DLL installed (SHA-256
`56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb`). It is
currently running, so run #362 was not installed. The latest supplied run #353
diagnostics through 2026-12-04 12:14:28 UTC show “Mirage” paused at 2.165
seconds, no decoder activity, no active capture, and zero callbacks in flight.
These logs do not validate run #362. Playback ownership and attribution across
track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown,
exact active-instance skip, and end-to-end stalled-playback recovery remain
open. PR #64 remains open and unmerged; merge and official release remain
separate gates.

## December 4 run 361 exact-head verification

PR #64 head `92cc3ea96719549ffed7b9cc6ce183bb6f8c0ed8` (parent
`262c6008dbaad507e91de5221a9e7ee700d3789b`) passed all four jobs in
[GitHub Actions run #361](https://github.com/wefalltomorrow/Soggfy/actions/runs/47330894541): native regressions, both seeded sanitizer campaigns, and Windows regression/build/package checks.

Independent verification of Actions artifact 15840561008 passed: the outer
archive is 3,380,187 bytes with SHA-256
`e62763b474903114cba8a52cde3a96eb19bb67cb3be31c49ac4006646646fc8a`; the
35-member RC88 package is 3,382,572 bytes with SHA-256
`81ef106a27cfd969595467d0c9b01cc30a3622f1835d8ef964fc70f6a2fcc2a3`. The
audit checked ZIP integrity and safe unique paths, all seven manifest hashes,
validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged
source/text files against the exact PR head, and the embedded Classic UI fixes.
It also confirmed the installer label correction is included in the package.
The reusable verifier and machine-readable report are
`outputs/verify_run361_independent.py` and
`outputs/Soggfy-run361-package-evidence.json`; the outer artifact and inner
package are retained under `outputs/`.

This verifies the exact-head CI package, not live Spotify acceptance. Spotify
still has the older run #353 DLL installed (SHA-256
`56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb`). The
latest run #353 diagnostics, through 2026-12-04 12:14:28 UTC, show “Mirage”
paused at 2.165 seconds, with no decoder activity, no active capture, and zero
callbacks in flight. The run #361 package has not been installed. No forced
Spotify process termination was used. Playback ownership and attribution across
track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown,
exact active-instance skip, and end-to-end stalled-playback recovery remain
open. PR #64 remains open and unmerged; merge and official release remain
separate gates.

## December 4 run 360 exact-head verification

PR #64 head `262c6008dbaad507e91de5221a9e7ee700d3789b` (parent `1cb627113fb9368c5c6641eb7eb65da8c665f606`) passed all four jobs in [GitHub Actions run #360](https://github.com/wefalltomorrow/Soggfy/actions/runs/47323744835). Independent verification of Actions artifact 15834983897 passed: outer archive 3,379,875 bytes, SHA-256 `7eb30c29d2291bf02f91fe80becbd2f6bd71e96059fd9999b47b132efc247114`; inner 35-member RC88 package 3,382,230 bytes, SHA-256 `6d40a31ddff7dc782a2b3ce57f6ccc8248b41f8f712fedce29baf06feac493d6`. The verifier checked ZIP integrity and safe unique paths, seven manifest hashes, validation-worker binding, AMD64 PE32+ structure and imports, 27 packaged source-text files against the exact head, and the embedded Classic UI fixes. Machine-readable evidence and verifier: `outputs/Soggfy-run360-package-evidence.json` and `outputs/verify_run360_independent.py`. This commit contains documentation-only changes over code commit `5dcfe8328c43d81d1741d1a174bd6397bfee65dc`.

The run #360 package has not been installed. The installed Spotify DLL remains the run #353 candidate (SHA-256 `56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb`). The latest local logs through 2026-12-04 11:51:18 UTC record a Ticon — “Mirage” attempt failing before capture because its media snapshot became stale; subsequent diagnostics show playback paused, no decoder activity and zero callbacks in flight. These logs do not validate run #360. Previously accepted live checks and remaining playback ownership, transition isolation, callback teardown, exact active-instance skip and stalled-playback recovery requirements remain as recorded below. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 4 run 359 exact-head verification

PR #64 head `1cb627113fb9368c5c6641eb7eb65da8c665f606` (parent `5dcfe8328c43d81d1741d1a174bd6397bfee65dc`) passed all four jobs in [GitHub Actions run #359](https://github.com/wefalltomorrow/Soggfy/actions/runs/47320296135). Independent verification of Actions artifact 15835605064 passed: outer archive 3,379,649 bytes, SHA-256 `7396753456df4ef6a96e0308f42c09a997301e32fbe11a10f6ea4d56ccfb2fbf`; inner 35-member RC88 package 3,382,020 bytes, SHA-256 `6d4dfa2af94bd3ff0729dfaeb73944b7e4e553c7319346d450060edf8610adc3`. The verifier checked ZIP integrity and safe unique paths, seven manifest hashes, validation-worker binding, AMD64 PE32+ structure and imports, 27 packaged source-text files against the exact head, and the embedded Classic UI fixes. Machine-readable evidence and the verifier are `outputs/Soggfy-run359-package-evidence.json` and `outputs/verify_run359_independent.py`. This commit contains documentation changes only over code commit `5dcfe8328c43d81d1741d1a174bd6397bfee65dc`.

The run #359 package passes exact-head CI and package verification, but it has not received live Spotify acceptance. The installed DLL is still the older run #353 candidate. Live playback, ownership, transition isolation, callback teardown, exact active-instance skip, and stalled-playback recovery remain open as recorded below. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 4 run 358 exact-head verification

PR #64 head `5dcfe8328c43d81d1741d1a174bd6397bfee65dc` (parent `beb13bce79956d229fc9fe3cfffa5b8df8943dcd`) passed all four jobs in [GitHub Actions run #358](https://github.com/wefalltomorrow/Soggfy/actions/runs/47312567934). Independent verification of Actions artifact 15831326088 passed: outer archive 3,379,072 bytes, SHA-256 `a66f2a2b20bda7311c0a1ef23f7009813b89096041db3d998e86f17a6cacb9f6`; inner 35-member RC88 package 3,381,447 bytes, SHA-256 `a254b0627c0121cff7c5f69e0fb23fa3f5b4145630666a2a23e810c77de0d092`. The verifier checked ZIP integrity and safe unique paths, seven manifest hashes, validation-worker binding, AMD64 PE32+ structure and imports, 27 packaged source-text files against the exact head, and the embedded Classic UI fixes. Machine-readable evidence and the verifier are `outputs/Soggfy-run358-package-evidence.json` and `outputs/verify_run358_independent.py`. This commit contains documentation changes only over the code tested at `beb13bce79956d229fc9fe3cfffa5b8df8943dcd`.

This verifies the exact-head CI package, not live Spotify behavior. The installed DLL is still the older run #353 candidate; run #358 has not been installed. Live playback, ownership, transition isolation, callback teardown, exact active-instance skip, and stalled-playback recovery remain open as recorded below. The supported Windows desktop-control discovery exhausted its prescribed retries, so Spotify was not force-closed and installation remains pending. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 4 run 357 exact-head verification and live acceptance update

PR #64 head `beb13bce79956d229fc9fe3cfffa5b8df8943dcd` passed all four jobs in [GitHub Actions run #357](https://github.com/wefalltomorrow/Soggfy/actions/runs/47124226018): native regressions, two seeded ASan/UBSan campaigns, and Windows build/package checks. Independent verification passed for the 35-member RC88 package (3,380,734 bytes; SHA-256 `c5ff477758e42e7ea607eb031f8c5600fe7f65c69a2e4459ba7fb5a6ff4a6c65`); machine-readable evidence is in `outputs/Soggfy-run357-package-evidence.json`. The staged DLL hash is `27eb34a824441f93f37335475c1ae3e9ec572e9757764cebeaa9f89103bacf3e`.

The installed Spotify-directory DLL is still the run #353 candidate (SHA-256 `56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb`), so run #357 has not received live acceptance. Spotify was running and the supported desktop-control service failed its initial discovery and prescribed retries; no force-close was used. Installation and post-install playback checks remain pending.

Review of `Soggfy.log` on December 4 found eight complete listen-confirmation and publication sequences from the installed run #353 candidate: Ace Ventura — “Going Back”; Dabin — “Hold feat. Daniela Andrade - Fred V & Grafix Remix”; Freedom Fighters — “Million Little Pieces”; Digitalism — “I Want I Want”; Daft Punk — “Fresh”; Uncle Murda — “Get The Strap (feat. Casanova, 6ix9ine & 50 Cent)”; LNDN DRGS — “Frank White”; and Ben Böhmer — “In Memoriam.” Each published MP3 passed a full FFmpeg decode with exit code 0. This verifies file decodability for these recordings, not playback-instance ownership or isolation across ads, DJ speech, or interstitials. The latest “The World That You Know” attempts failed before capture with a stale/unavailable media snapshot; diagnostics show no active capture and zero callbacks in flight while idle.

Previously accepted Classic Generate M3U save-dialog export (25 local entries), exact-recording downloaded-track skip (one identity), and decoder smoke checks across a track change and restart remain accepted. Still open are playback-instance ownership and complete attribution across track/ad/DJ/interstitial transitions; callback drain and synchronized shutdown across queued, running, cancellation, race, and failure paths; exact active-instance current-track skip; and end-to-end stalled-playback recovery. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending ownership, provenance, completeness, preservation, and lifecycle evidence. CI and package verification do not establish retail acceptance. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 355 exact-head package and live acceptance

PR #64 commit 468b2299f1095290eaeee50fff8b2dd11b655e0a (parent 527b7f58386aeb9bbc8e6ad672783a1a8a3d711c) passed all four jobs in [GitHub Actions run #355](https://github.com/wefalltomorrow/Soggfy/actions/runs/47117756308): native regressions, two seeded ASan/UBSan campaigns, and Windows regression/build/package checks. Its five-file change adds a bounded callback rollback drain and race/timeout coverage.

Independent verification passed for Actions artifact 15731765726 (3,378,439 bytes; SHA-256 fcf1a3f7326cc2800cc65a59f168288d770e967935407d5b323ea58fc05af69f) and its 35-member RC88 package (3,380,701 bytes; SHA-256 cb8bb6b53128f83881e05520ca90b2cd32a07129d346f86f49f3511387058fab). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U behavior, 27 packaged source/text files against the exact head, and exact head/parent/change scope. The verifier and evidence report are outputs/verify_run355_independent.py and outputs/Soggfy-run355-package-evidence.json.

The installed Spotify-directory version.dll still matches the run #353 candidate (SHA-256 56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb); run #355 has not been installed. Live logs show Alpha Portal — “Creatures - Original mix” reached Ogg EOS at 446.667 seconds, completed listen confirmation, published the MP3, and passed a full FFmpeg decode. This adds one accepted complete capture to the five prior captures. Day Din — “Parallels” reached Ogg EOS but was withheld: the next identity arrived about 1.6 seconds after the confirmed near-end pause, beyond the previous 1.5-second confirmation window. The working tree now extends that window to two seconds and adds regression coverage for the 1.6-second transition and a stale pause after 2.1 seconds. `git diff --check` passes; the change awaits the next CI run.

Previously accepted checks also include Classic Generate M3U save-dialog export (25 entries resolving to local audio), exact-recording downloaded-track skip for one Spotify identity, and decoder smoke checks after a track change and Spotify restart. Still unproven are playback-instance ownership and complete attribution across track/ad/DJ/interstitial transitions, callback completion and synchronized teardown across queued/running/cancellation/race/failure paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending ownership, provenance, completeness, preservation, and lifecycle evidence. CI and package verification do not establish retail acceptance. PR #64 remains open and unmerged; merge and official release remain separate gates.
## December 3 run 352 exact-head package and live status

PR #64 head 2491c261a4880cea6e5247a210f7af13a56af1b6 (parent 4d056af4e097e63de0c67321cd10b661820cc66d) passed all four jobs in [GitHub Actions run #352](https://github.com/wefalltomorrow/Soggfy/actions/runs/47099592923): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. The change scope is CHANGELOG.md, native/ui/classic_recovery.js, and tests/classic_recovery_test.js. It fixes recovery dispatch so only one Next API is selected when PlayerAPI.skipToNext exists but returns undefined; tests cover both preferred and fallback behavior.

Independent verification passed for Actions artifact 15716625360 (3,378,251 bytes; SHA-256 8ed7f365a21a1c362bac2f1a3205f518d395de1fbfece2f45b7432b42a915d93) and its 35-member RC88 package (3,380,623 bytes; SHA-256 399d3f3d2cc3d660ef61e182d8f98d6c3ecb3717b90ea9453d6049b4ddf079a5). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U fix, all 27 packaged source/text files matching the exact head, and exact head/parent/change scope. The verifier and machine-readable report are outputs/verify_run352_independent.py and outputs/Soggfy-run352-package-evidence.json.

The installed `%APPDATA%\Spotify\version.dll` matches the run #352 package member exactly (SHA-256 56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb). The original version.dll.soggfy-backup remains unchanged (SHA-256 2daaad042fc23d79115a50dbb1274459dfa251bcdc4d0cefb9f763432871dd2e). Seven Spotify processes started between 12:10:48 and 12:10:50 UTC and load the candidate from the Spotify install directory; Soggfy.log records configuration at 12:10:51 UTC. Diagnostics through 12:12:51 UTC show Spotify paused on Digicult — “The Optimist - Original Mix” at 19.387 seconds, with zero decoder calls and zero callbacks in flight. No post-restart playback, capture, or publication is recorded. This verifies candidate installation, restart, and load, but not active playback, capture attribution, or callback drain. The established desktop playback-control path failed with GetCursorPos failed: Access is denied, so no new UI-driven acceptance is claimed.

Previously accepted checks remain the Classic Generate M3U save-dialog export (25 entries resolving to local audio), exact-recording downloaded-track skip for one Spotify identity, and decoder smoke checks after a track change and Spotify restart. Still open: playback-instance ownership and complete capture attribution across track, ad, DJ, and interstitial transitions; callback completion and synchronized teardown across queued/running, cancellation, race, and failure paths; exact active-instance current-track skip; and end-to-end stalled-playback recovery. Native podcast MP3 capture and saved-recording metadata refresh remain disabled pending ownership, provenance, completeness, preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 347 exact-head package verification

PR #64 head c226f8b40b6ab74ea51262e5cd4fbdf547dfbc45 (parent 9e5907cb1c845a7cc77c6b1b5e5545e5b4450420) passed all four jobs in [GitHub Actions run 347](https://github.com/wefalltomorrow/Soggfy/actions/runs/47072153863): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15703337229 (3,376,830 bytes; SHA-256 4e45ddcbb95c89f6692b23743b503bf4baad630e90a3fc94b89367e061bb576f) and its 35-member RC88 package (3,379,086 bytes; SHA-256 fbaf8b84751075f695354a6cef38891e8ccd1b055e31ff88e0300caa27fff080). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U fix, all 27 packaged source/text files matching the exact PR head, and exact-head parent/change scope. Compared with run 346, only MILESTONES.md and README.md differ in the package; release binaries are byte-identical. The independent verifier and machine-readable report are outputs/verify_run347_independent.py and outputs/Soggfy-run347-package-evidence.json.

Run 347 adds no new live-acceptance evidence. The installed Spotify-directory version.dll remains the run #346 candidate (2,401,620 bytes; SHA-256 710a02434c17f7fc698db852ee4a0d057a73ee62c96c9c26bcf262b2232f95ec); run 347 changes documentation only, and the release binaries are byte-identical. Soggfy.log records Downloads=1 at 2026-12-03 08:31:59 UTC and has no later decoder, capture, or publication event. Diagnostics through 2026-12-03 09:39:39 UTC show Spotify paused on “There Are Worse Games To Play/Deep In The Meadow/The Hunger Games Suite” at 2.515 seconds (playing=0, eligible=0, active=0, ready=0). The latest decoder probe reports no calls and zero callbacks in flight. Previously accepted live checks remain the Classic Generate M3U save-dialog export (25 entries resolving to local audio), exact-recording downloaded-track skip for one Spotify identity, and decoder smoke checks after a track change and Spotify restart.

Still open: runtime provider/playback-instance ownership and complete capture attribution across track, ad, DJ, and interstitial transitions; callback completion and synchronized teardown across queued/running, cancellation, race, and failure paths; exact active-instance current-track skip; and stalled-playback recovery. The prior supported desktop-control path failed with GetCursorPos failed: Access is denied, so no new UI-driven acceptance is claimed. Native podcast MP3 capture and saved-recording metadata refresh remain deliberately disabled pending their separate ownership, provenance, completeness, preservation, and lifecycle requirements; CI success does not enable or accept these paths. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 345 exact-head package verification

PR #64 commit 155f0be2eee4cad944bbb7a20c4e310b77e6e718 (parent bf38b0eb68c89d6060722ae5ebe9ac489c188f00) passed all four jobs in [GitHub Actions run 345](https://github.com/wefalltomorrow/Soggfy/actions/runs/47059847977): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15698570297 (3,376,184 bytes; SHA-256 5b8ce0f01f2f7ac90907a6f5942dc5463f38693007c831f06af67d0417679a3d) and its 35-member RC88 package (3,378,433 bytes; SHA-256 09164c2d7cda7a3e10c701790c990aef52a30aeac6e8ac4749dbe4d5640c4abb). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U fix, all 27 packaged source/text files matching the exact PR head, and exact-head parent/change scope. The expected four changed paths are MILESTONES.md, README.md, outputs/Soggfy-run344-package-evidence.json, and outputs/verify_run344_independent.py. Compared with run 344, only README.md and MILESTONES.md differ inside the package; release binaries are byte-identical. The independent verifier and machine-readable report are outputs/verify_run345_independent.py and outputs/Soggfy-run345-package-evidence.json.

Run 345 adds no new live-acceptance evidence. Previously accepted checks remain the 25-entry Classic M3U export with all entries resolving to local audio, exact-recording downloaded-track skip for one track identity, and decoder smoke checks after a track change and Spotify restart. The December 3 logs show metadata callback/library-index activity but no new playback, decoder probe, capture publication, or callback-drain evidence. Playback ownership and capture attribution through track/ad/DJ/interstitial transitions, callback drain with synchronized shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.
## December 3 run 344 exact-head package verification

PR #64 commit `bf38b0eb68c89d6060722ae5ebe9ac489c188f00` (parent `9a082f9e5dcbcab1482b3bcb1269161df1d450c2`) passed all four jobs in [GitHub Actions run 344](https://github.com/wefalltomorrow/Soggfy/actions/runs/47056654188): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15695619525 (3,375,881 bytes; SHA-256 `b1387e8399e25ad6a6ee95b997c88d7beed9a1318df7404744c47f206060627d`) and its 35-member RC88 package (3,378,127 bytes; SHA-256 `a149fa7e261b738f125a6dceaad2c7814b07fe5caa9cced2ad08b8950b5b849b`). The verifier checked outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head, the embedded Classic M3U fix, and exact head/parent/change scope. Compared with run 343, only README.md and MILESTONES.md changed inside the package; release binaries are byte-identical. The repeatable verifier and report are `outputs/verify_run344_independent.py` and `outputs/Soggfy-run344-package-evidence.json`; the downloaded Actions artifact is `outputs/Soggfy-Windows-x64-run344-artifact.zip`.

Run 344 adds no new live-acceptance evidence. The previously accepted Classic Generate M3U export (25 valid entries), exact-recording downloaded-track skip (one identity), and decoder smoke checks across a track change and Spotify restart remain the accepted scope. Playback ownership and capture attribution through track/ad/DJ/interstitial transitions, callback drain with synchronized shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 343 exact-head package verification

PR #64 commit 9a082f9e5dcbcab1482b3bcb1269161df1d450c2 (parent 634622645818802acedbd855ebcd66a2152e93ee) passed all four jobs in [GitHub Actions run 343](https://github.com/wefalltomorrow/Soggfy/actions/runs/47052169373): native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15694022111 (3,375,368 bytes; SHA-256 026eb16e36b25b778290b18c7ad339c8b161a9d30d95f4858efcd0cf0fd40a64) and its 35-member RC88 package (3,377,605 bytes; SHA-256 bbc74ff34f651d2d7ff4cacaa5653ad89909fc094338efdff9e910ab95e9ba2c). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head matching for all 27 packaged source/text files, the embedded Classic M3U fix, and exact head/parent/change scope. Compared with run 341, only README.md and MILESTONES.md differ inside the package; release binaries are byte-identical. The repeatable verifier, JSON report, downloaded artifact, and packaged ZIP are retained in outputs/verify_run343_independent.py, outputs/Soggfy-run343-package-evidence.json, outputs/Soggfy-Windows-x64-run343-artifact.zip, and outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run343.zip.

The December 3 desktop retry observed Spotify Windows x64 1.3.1.234 paused at 0:02 of “There Are Worse Games To Play/Deep In The Meadow/The Hunger Games Suite”; the Soggfy Downloads control was disabled. The accessibility tree was readable, but the Play click and a safe focus-navigation attempt both failed with GetCursorPos failed: Access is denied. A fresh read confirmed playback remained paused. No new capture or playback-ownership acceptance is claimed. Soggfy.log still ends at 2026-12-03T04:33:47Z with downloads disabled; subsequent diagnostics activity is metadata-callback/library-index only, without new decoder, capture, publication, or callback-drain evidence. Playback ownership and attribution across track/ad/DJ/interstitial transitions, synchronized callback drain and shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.


## December 3 run 341 exact-head package verification

PR #64 commit 2ad726d964e4c4b400c0b863c12cbc10ecd1eca2 (parent 48daf47269e74822bee69b7b05b7cdb25ee25efd) passed all four jobs in [GitHub Actions run 341](https://github.com/wefalltomorrow/Soggfy/actions/runs/47046164107): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15690648419 (3,374,967 bytes; SHA-256 bfd3b4e0b588653e2d89670ff89ea6268a6a3ed24297ba90887b50015f94498c) and its 35-member RC88 package (3,377,178 bytes; SHA-256 e5fb844ef66ed4d4f0ae8b73c427ff02124249f87ac80a6e2a57f7b3b6c67cce). Checks covered outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head parent and change scope, the embedded Classic M3U fix, and all 27 packaged source/text files matching the exact PR commit. Compared with run 340, only README.md and MILESTONES.md changed in the package; release binaries are byte-identical. The verifier and report are outputs/verify_run341_independent.py and outputs/Soggfy-run341-package-evidence.json; the downloaded Actions artifact is outputs/Soggfy-Windows-x64-run341-artifact.zip.

This verifies CI and package provenance, not full live acceptance. The latest inspected diagnostics at 2026-12-03 06:38 UTC contain metadata-callback and status-queue activity only. Soggfy.log ends at 04:33:47 UTC with downloads disabled and has no later decoder, capture, or shutdown evidence. Previously accepted live checks remain the 25-entry Classic M3U save-dialog export, exact-recording skip for one track identity, and decoder smoke checks across a track change and Spotify restart. Playback ownership, capture attribution across track/ad/DJ/interstitial transitions, synchronized callback drain and shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; the public RC88 prerelease has not been updated, and merge and official release remain separate gates.


## December 3 run 339 exact-head package verification

PR #64 head 36ddd6470d3767cc09cdf250574bb8a856719149 (parent c13a28dac4c1dfbf992da94d17df892b42ae7c2c) passed all four jobs in [GitHub Actions run 339](https://github.com/wefalltomorrow/Soggfy/actions/runs/47040497820): native regressions, both seeded sanitizer campaigns, and the Windows release build/package suite. Independent verification passed for Actions artifact 15689065948 (3,374,296 bytes; SHA-256 414db63cb4db834452861b64c4d982ccf1e7abbc0e8954f24f989263e9da3ff7) and its 35-member RC88 package (3,376,465 bytes; SHA-256 8e54fccc1a92cc7dab5a9650d0f0eae74326d351b646383df9e758e24a7cd8bf). Checks covered outer and inner ZIP integrity, safe unique members, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U fix, exact-head matching for all 27 packaged source/text files, and exact head/parent/change scope. Compared with run 338, only README.md and MILESTONES.md changed in the package; release binaries are byte-identical. The verifier, evidence report, Actions artifact, and package are retained in outputs/verify_run339_independent.py, outputs/Soggfy-run339-package-evidence.json, outputs/Soggfy-PR64-run339-artifact.zip, and outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run339.zip.

This documentation-only pass verifies exact-head CI and package provenance; it does not add live Spotify acceptance. Playback ownership, complete attribution across track/ad/DJ/interstitial transitions, synchronized callback drain and shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 338 exact-head package verification

PR #64 head `c13a28dac4c1dfbf992da94d17df892b42ae7c2c` (parent `b0dfcdfb849af235acfe3b9f151f0a84a14722b1`) passed all four jobs in [GitHub Actions run 338](https://github.com/wefalltomorrow/Soggfy/actions/runs/47037621086): native regressions, both seeded sanitizer campaigns, and the Windows release build/package suite. Independent verification passed for Actions artifact 15686462959 (3,373,901 bytes; SHA-256 `27395806eb9684346f4994f52704b2e0eacda6762e33da7181308c63cff665ea`) and its 35-member RC88 package (3,376,051 bytes; SHA-256 `f0da979efa304e1585d11020deb1a8d1a70a5a3ae04700e6553e988e5e2d873d`). Checks covered outer and inner ZIP integrity, safe unique members, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, the embedded Classic M3U fix, exact-head matching for all 27 packaged source/text files, and exact head/parent/change scope. Compared with run 337, only README.md and MILESTONES.md changed in the package; all release binaries are byte-identical. The verifier, evidence report, Actions artifact, and package are retained in `outputs/verify_run338_independent.py`, `outputs/Soggfy-run338-package-evidence.json`, `outputs/Soggfy-PR64-run338-artifact.zip`, and `outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run338.zip`.

This documentation-only pass closes exact-head CI and package-provenance checks; it does not add live Spotify acceptance. The most recent recorded live tests remain the run 337 install checks below. Playback ownership, complete attribution across track/ad/DJ/interstitial transitions, synchronized callback drain and shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; merge and official release remain separate gates.

## December 3 run 337 live acceptance status

PR #64 source head `b0dfcdfb849af235acfe3b9f151f0a84a14722b1` (parent `c1c105991d40b4c68524a4f4b8bd109f1e16a42b`) passed all four jobs in [GitHub Actions run 337](https://github.com/wefalltomorrow/Soggfy/actions/runs/47031964284). Independent verification passed for Actions artifact 15684517557 (3,372,855 bytes; SHA-256 `c8955992f4b884997e5d9855f7b2eb8bb883f9a6f39c7ce2dd645dec93102b8b`) and its 35-member RC88 package (3,375,020 bytes; SHA-256 `a35884ba67cbe70b78cfbfb01bae939f14b387054bbe6e86118fb94e654fbb36`). Checks passed for outer/inner ZIP integrity and safe unique members, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and all 27 packaged source/text files matching the exact PR head. The repeatable verifier, evidence JSON, downloaded artifact, and RC88 package are retained in `outputs/verify_run337_independent.py`, `outputs/Soggfy-run337-package-evidence.json`, `outputs/Soggfy-PR64-run337-artifact.zip`, and `outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run337.zip`.

The installed Spotify-directory `version.dll` is 2,401,620 bytes and SHA-256 `710a02434c17f7fc698db852ee4a0d057a73ee62c96c9c26bcf262b2232f95ec`, matching the run 337 candidate; read-only process-module inspection observed it loaded by the running Spotify processes. The pinned Spotify 1.3.1.234 production scanner had already returned all six capture targets. Live checks recorded below establish a track-change decoder smoke test and post-relaunch decoder activity, a successful 25-entry Classic M3U export, and exact-recording skip for one Spotify track identity with the prior output retained. These results do not prove page ownership or clean isolation across playback transitions, synchronized shutdown, or stalled-playback recovery. Those runtime checks remain open. PR #64 remains open and unmerged; no official release was created.

## December 1 run 331 and independent package verification

Documentation-only PR-head commit ce6f5a548c84ed1ee195c59b015d856dd3a29405 (parent 2ee8002e31d3196cbbab7cdc09b09ee72c0f43fd) passed all four jobs in [GitHub Actions run 331](https://github.com/wefalltomorrow/Soggfy/actions/runs/46576430166): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15452673787 (3,366,623 bytes; SHA-256 ec5035f6b3e7de424934e740392648ee91c4e54a61c4976c40f693c65cf1486d) and its 35-member RC88 package (3,369,178 bytes; SHA-256 5010ff0f7e7f5af549187287a1d33ddc7bf4eede8de4b9ada211cd01415a04b7). Checks covered outer/inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and exact-head README/MILESTONES content. Compared with run 330, only README.md and MILESTONES.md changed; release binaries are byte-identical. The verifier, evidence report, and artifact are retained in outputs/verify_run331_independent.py, outputs/Soggfy-run331-package-evidence.json, and outputs/Soggfy-PR64-run331-artifact.zip.

This documentation-only pass verifies exact-head build/package provenance, not live Spotify acceptance. Runtime evidence for playback ownership, complete capture attribution across track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, exact-instance skip, stalled-playback recovery, and Classic Generate M3U save-dialog acceptance remains outstanding. PR #64 remains open and unmerged; live installation/restart, merge, and official release remain separate gates.

## December 1 run 330 and independent package verification

Documentation-only PR-head commit 2ee8002e31d3196cbbab7cdc09b09ee72c0f43fd (parent b9663201df4318ef17807c887178b33e5efd5a26) passed all four jobs in [GitHub Actions run 330](https://github.com/wefalltomorrow/Soggfy/actions/runs/46569986863): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15450158150 (3,366,363 bytes; SHA-256 c27b9a4da08248daf39a3a81b58281d7c58601ccc74ce7b6fa76e5fe8dac8453) and its 35-member RC88 package (3,368,918 bytes; SHA-256 c10bd6bc6bad3aa1adcb86436cd6c5b15112ce8a3a483c6e907c5fe9f5fbb70c). Checks covered outer/inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and exact-head README/MILESTONES content. Compared with run 329, only README.md and MILESTONES.md changed; release binaries are byte-identical. The verifier, evidence report, and artifact are retained in outputs/verify_run330_independent.py, outputs/Soggfy-run330-package-evidence.json, and outputs/Soggfy-PR64-run330-artifact.zip.

This documentation-only pass verifies exact-head build/package provenance, not live Spotify acceptance. Runtime evidence for playback ownership, complete capture attribution across track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, exact-instance skip, stalled-playback recovery, and Classic Generate M3U save-dialog acceptance remains outstanding. PR #64 remains open and unmerged; live installation/restart, merge, and official release remain separate gates.

## December 1 run 329 and independent package verification

PR-head commit b9663201df4318ef17807c887178b33e5efd5a26 (parent aea3203a80b4e4972997197aa1963d10fc7577ec) passed all four jobs in [GitHub Actions run 329](https://github.com/wefalltomorrow/Soggfy/actions/runs/46561405558): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows media-observer, maintenance, publication/settings/metadata, build, and packaging checks.

Independent verification passed for Actions artifact 15445524792 (3,366,119 bytes; SHA-256 94deff137a7c987c735966dbe5f6e99c27546d5f5c1b37c8d0ace84811a2bf1f) and its 35-member RC88 package (3,368,693 bytes; SHA-256 9bf46c03435840dd234eb52c8aff227342b04b439b5c621206ddd2ba5bb80e9e). Checks covered outer/inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and exact-head README/MILESTONES content. Compared with run 328, only README.md and MILESTONES.md changed; release binaries are byte-identical. The verifier, evidence report, and artifact are retained in outputs/verify_run329_independent.py, outputs/Soggfy-run329-package-evidence.json, and outputs/Soggfy-PR64-run329-artifact.zip.

This documentation-only CI pass verifies exact-head build/package provenance, not live Spotify acceptance. The production scanner finding for the pinned Spotify 1.3.1.234 client is recorded below. Provider/playback ownership, active capture attribution across track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, exact-instance skip, stalled-playback recovery, and Classic Generate M3U save-dialog acceptance still require runtime evidence. PR #64 remains open and unmerged; live installation/restart, merge, and official release remain separate gates.

## December 1 run 328 and independent package verification

PR-head commit aea3203a80b4e4972997197aa1963d10fc7577ec (parent 184e51feb596d98027158bd66380f5e70df0e7e0) passed all four jobs in [GitHub Actions run 328](https://github.com/wefalltomorrow/Soggfy/actions/runs/46558613771): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows media-observer, maintenance, publication/settings/metadata, build, and packaging checks.

Independent verification passed for Actions artifact 15445672371 (3,365,785 bytes; SHA-256 d29a873938f7e18f1dbecd9b60678bea388fbd09cd7f2ed022b165f992102e8a) and its 35-member RC88 package (3,368,378 bytes; SHA-256 c8573eeb48844a5eb1e384d7b5986b4e76a486a77f433aa46104a5c4e3f7e802). The audit verified outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head README/MILESTONES text, and release binaries byte-identical to verified run 327. The packaged README and milestones match this exact PR head; the source commit also updates SPOTIFY_COMPATIBILITY.md. The verifier, evidence report, and downloaded artifact are retained in outputs/verify_run328_independent.py, outputs/Soggfy-run328-package-evidence.json, and outputs/Soggfy-PR64-run328-artifact.zip.

This verifies CI and package provenance, not live Spotify acceptance. The production scanner found all six capture targets in the pinned 1.3.1.234 DLL, but provider/playback ownership, active capture attribution across track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, exact-instance skip, stalled-playback recovery, and Classic Generate M3U save-dialog acceptance still require runtime evidence. PR #64 remains open and unmerged; live installation/restart, merge, and official release remain separate gates.

## December 1 production capture scanner check

The production C++ spotify::DiscoverHookTargets implementation was compiled with Zig C++ and run against the installed Spotify.dll, mapped from its PE file layout into the image layout expected by the scanner. The input is the pinned 1.3.1.234 client (42,852,224 bytes; SHA-256 210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f; image size 0x2917000). Discovery returned Found with all six unique targets: OggPageSeek=0xebef18, FormatSniff=0xe9c550, FlacInit=0xe95f2c, FlacRead=0xe9663c, FlacFrame=0xe969f4, and FlacError=0xe959d0. This closes the prior gap where only the independent Python mirror had been run on the pinned binary. It verifies exact-binary target discovery and layout checks; it does not validate callback ABI semantics, decoder-to-playback ownership, transitions, or shutdown behavior. The temporary scanner harness and compiler are in the ignored build directory; no Spotify or Soggfy installation files were changed.

The supplied logs were rechecked through December 1 01:49:11 UTC. The final diagnostic samples show playback paused at position 0, no decoder-call delta, zero callbacks in flight, and the capture failing closed after the media snapshot became stale. They therefore still do not provide active playback acceptance. Provider selection and playback ownership, complete attribution across track/ad/DJ/interstitial changes, callback drain and synchronized shutdown while active, exact-instance skip, stalled-playback recovery, and the Classic Generate M3U menu/save-dialog flow remain unresolved runtime evidence.

## December 1 run 327 candidate verification

The immediately preceding candidate revision, 184e51feb596d98027158bd66380f5e70df0e7e0, passed all four jobs in GitHub Actions run 327: native regressions, two seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. Independent verification passed for artifact 15443805549 (3,364,866 bytes; SHA-256 41fae1f21491c9e0e1bb0718ea8f50a317f73b8c305d8b5f397351f16a505745) and its 35-member RC88 package (3,367,501 bytes; SHA-256 0351fd7a767cfb68d4d11f6d587d91e5f69ed791afbfd02a8251d191b89097b9). Checks covered ZIP integrity and safe unique paths, seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head documentation, and byte-identical release binaries versus run 326. The current follow-up changes documentation only; the scanner finding is separately recorded above. Evidence is retained in outputs/Soggfy-run327-package-evidence.json, outputs/verify_run327_independent.py, and outputs/Soggfy-PR64-run327-artifact.zip.

## December 1 verification bundle 326 / GitHub Actions workflow run 326

PR #64 head dde934eaf725be2c59f4fbd28e76b7896d055a11 (parent f8a9efb912b0106e406eee32cf5f4d8c9a697daf) passed all four jobs in [GitHub Actions workflow run 326](https://github.com/wefalltomorrow/Soggfy/actions/runs/46548461117): native regressions, two seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks. This includes the post-RC74 capture, maintenance transaction, watch-conversion, Classic export acknowledgement, diagnostics, and Windows regression suites.

Independent verification passed for artifact 15441485433 (3,364,616 bytes; SHA-256 757409fd6154e1711c9ce7eb1291c244945110a188649c3f17ece67a1e003d7e) and its 35-member RC88 package (3,367,260 bytes; SHA-256 3cac5c5b1522f6c1dca77c7c067e7bf570f0a3fdcf2f30706d2d42033c27e5ee). ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head README/MILESTONES text, and release-binary identity against verified run 325 passed. The independent verifier, evidence JSON, and downloaded artifact are retained in outputs/verify_run326_independent.py, outputs/Soggfy-run326-package-evidence.json, and outputs/Soggfy-PR64-run326-artifact.zip.

The installed Spotify client DLL was rechecked read-only on December 1: ProductVersion 1.3.1.234, 42,852,224 bytes, SHA-256 210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f. The November 30 static audit found all six capture patterns uniquely within expected executable function ranges and passed layout checks; this remains static evidence and does not prove callback ABI, playback ownership, or live behavior. The installed Soggfy version.dll remains 2,394,964 bytes with SHA-256 9c665ad05b17961158779e78ce4475b5a6f2fae4bd45f02801821274c0176214.

Soggfy.log through November 30 23:29:58 UTC records 103 listen completions, 97 completed publications, 180 Ogg BOS events, 149 EOS events, and 14 invalid Ogg sequence refusals. The latest Soggfy-diagnostics.log spans December 1 00:22:20-00:24:51 UTC and contains 288 media samples, all paused with exact identity and eligibility; all 74 decoder probes show no new calls and zero in-flight callbacks. A complete 2,353-file disk index was queried against 13 upcoming tracks and found zero matches. These observations do not prove active decoder progress, playback ownership, callback shutdown while active, track/ad/DJ/interstitial isolation, exact-instance skip, stalled-playback recovery, or the Classic Generate M3U menu/save-dialog flow. The installed Spotify DLL was not passed directly to the production C++ scanner during this pass; the available exact-client signature evidence is the preserved static audit. Newer clients remain unsupported, including 1.3.10, whose mirrored scan also fails the separate speed/decoder checks.

This closes exact-head CI and package-provenance checks for the candidate, not retail acceptance. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending ownership, provenance, completeness, preservation, and lifecycle evidence. PR #64 remains open and unmerged; live installation/restart and official release remain separate gates.

## December 1 run 322: deterministic Windows expiry regression fix

PR-head commit `e449a2b34b67266041e57723768b7e86fb20b1bd` (parent
`9114c56fe50281adb2f84fb70fa6cba798345d4e`) passed all four jobs in
[CI run 322](https://github.com/wefalltomorrow/Soggfy/actions/runs/46480536775):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows regression/build/package suite. The Windows Classic M3U expiry test now
uses a synthetic time beyond the response lifetime instead of assuming the
runner has been up for eleven minutes.

Independent verification passed for Actions artifact 15408078407 (3,363,321
bytes; SHA-256
`256c1c9e3a399bd62094cb0589840aacdae677501d5bd0d9ba10962f8258f7c3`) and its
35-member RC88 package (3,365,938 bytes; SHA-256
`9eac98863cd511c89d128e2ca59f3135ba0883891fe455931afa822578dcd419`). Checks
covered ZIP integrity and safe paths, all seven manifest hashes, validation
worker binding, AMD64 PE32+ metadata/imports, exact head and parent, and exact
README/MILESTONES package text. Package content differs from verified Run 321
only in README.md and MILESTONES.md; the release DLL, launcher, and validation
worker are byte-identical. The verifier, report, and artifact are retained in
`outputs/verify_run322_independent.py`,
`outputs/Soggfy-run322-package-evidence.json`, and
`outputs/Soggfy-PR64-run322-artifact.zip`.

This closes the exact-head CI and package-provenance milestone, not retail
acceptance. Provider selection/page-to-playback association, complete capture
attribution through track/ad/DJ/interstitial transitions, callback drain and
synchronized shutdown, exact-instance skip, stalled-playback recovery, and the
Classic Generate M3U menu/save-dialog flow remain unaccepted. Native podcast
MP3 publication and saved-recording metadata refresh remain disabled pending
ownership, provenance, completeness, preservation, and lifecycle evidence.
Spotify 1.3.10 remains unsupported despite its exact-DLL static capture-pattern
audit because speed/decoder checks do not match and the production scanner was
not directly run against it; 1.3.11 and 1.3.12 remain unsupported. PR #64 stays
open and unmerged; installation, merge, and official release remain separate
gates.

## December 1 Spotify 1.3.10.2586 exact-DLL static audit

The preserved x64 installer stub `outputs/spotify-1.3.10.2586-audit-20261201/spotify_installer-1.3.10.2586.g81a118a22460-x64.exe` is Authenticode-valid from Spotify AB, has ProductVersion `1.3.10.2586.g81a118a22460`, is 161,310,152 bytes, and has SHA-256
`27e57a2a60fc3795d739ffe754b2a2701d9cc2f9a58e896182bcfb68ffb7fd11`. Its extracted x64 `Spotify.dll` is also Authenticode-valid from Spotify AB, ProductVersion `1.3.10.2586`, 44,297,600 bytes, SHA-256
`1828e414effc4a60a63c946fe304e2c208e7cfe499657fcfce52cc68c8b73a71`.

An independent Python PE mapper found one executable-section match for each of Soggfy's six capture signatures. Every match is inside a function with the expected size, and the source layout-spacing checks pass. This script mirrors the native scanner; the production C++ scanner was not directly run against this DLL. Playback-speed constructor discovery fails, and the exact pinned decoder identity/RVA checks do not match. Therefore 1.3.10 is only a static capture candidate: it remains unsupported, capture stays disabled by the exact-build gate, and playback speed stays fail-closed. No runtime or ABI claim is made. The audit script and JSON report are `outputs/spotify-client-static-audit-20261201.py` and `outputs/spotify-client-static-audit-20261201.json`.

## December 1 run 321: exact-head CI and independent package verification

PR-head commit `1802b4ab84e575e1121e77236128378953cdb8b0` (parent
`a9691ab3cb03e647af8d8b6aa02d3d73b9bb64fc`) passed all four jobs in
[CI run 321](https://github.com/wefalltomorrow/Soggfy/actions/runs/46470630783):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and
Windows regression/build/package checks.

Independent verification passed for Actions artifact 15403074419 (3,362,167
bytes; SHA-256
`bad85d0f6872283b4efcee6515c6690aaceac07a641e70e0382cbcaf9dd73878`) and
the 35-entry RC88 package (3,364,810 bytes; SHA-256
`f61ae8037476e8f8bc5b64e63a6be27f12fcc23978dc9a4b5cd52a63f15a978d`). ZIP
integrity and safe paths, all seven manifest hashes, validation-worker
binding, AMD64 PE32+ metadata/imports, exact head and parent, and packaged
source consistency passed. The three release binaries are byte-identical to
Run 319. Evidence is retained in `outputs/verify_run321_independent.py`,
`outputs/Soggfy-run321-package-evidence.json`, and
`outputs/Soggfy-run321-artifact.zip`.

Supplied pinned-client traces through November 30 show 57 listen completions,
51 successful publications, 782 active exact-identity samples, and 208
decoder-progress probes. They also show 14 invalid-Ogg refusals and
identity-protected refusals when existing files did not match. This is useful
live capture and safe-refusal evidence, but it does not prove decoder-to-track
ownership or correctness across every transition. Provider/page ownership,
callback drain and synchronized shutdown, full track/ad/DJ/interstitial
attribution, exact-instance skip, stalled-playback recovery, and the Classic
Generate M3U menu/save dialog remain unaccepted. Native podcast MP3 publication
and saved-recording metadata refresh remain disabled pending their ownership,
provenance, completeness, preservation, and lifecycle evidence. PR #64 remains
open and unmerged; live installation and official release remain separate
gates.

## December 1 run 320: exact-head CI and independent package verification

PR-head commit `a9691ab3cb03e647af8d8b6aa02d3d73b9bb64fc` (parent
`440c65cf72f0bf97332b27546fbb04799f4d0f9e`) passed all four jobs in
[CI run 320](https://github.com/wefalltomorrow/Soggfy/actions/runs/46453718701):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15395119463 (3,361,920
bytes; SHA-256
`23f80e0d82713a25db61dc5d25578ff06e19fcd617043f732b3b73aa2204b8e9`) and
its RC88 package (3,364,569 bytes; SHA-256
`cac642ba2329fa4f27eee930ac26a7b724015fdf7cd68f573764b43d5ca37ebe`). ZIP
integrity, safe paths, all seven manifest hashes, validation-worker binding,
AMD64 PE32+ metadata/imports, exact head and parent, packaged source/text
consistency, and byte-identical release binaries versus Run 319 passed. The
verifier, evidence report, artifact, and package are retained under `outputs/`.

This closes the exact-head CI and package-provenance milestone, not retail
acceptance. Runtime provider selection and decoder-to-playback ownership,
complete capture attribution through track/ad/DJ/interstitial transitions,
callback drain and synchronized shutdown, exact-instance skip, stalled-playback
recovery, and the Classic Generate M3U menu/save-dialog flow remain unverified.
Spotify 1.3.10 still lacks an exact DLL audit; 1.3.11 and 1.3.12 remain
unsupported. Native podcast MP3 publication and saved-recording metadata refresh
remain disabled pending ownership, provenance, completeness, preservation, and
lifecycle evidence. PR #64 remains open and unmerged; live installation and
official release remain separate gates.

## November 30 run 319: exact-head CI and independent package verification

PR-head commit `440c65cf72f0bf97332b27546fbb04799f4d0f9e` (parent
`db7cfe145de851085607aeb8906068668ac84de9`) passed all four jobs in CI run 319:
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and the Windows
regression/build/package suite.

Independent verification passed for Actions artifact 15395086243 (3,361,612
bytes; SHA-256
`c0d3bb8cb9ff84854442337dbc6e04965d185766165fb9a718efe46ec990c6d5`) and its
RC88 package (3,364,260 bytes; SHA-256
`b27db985d8fa58d0c8445c7d4061db144368dd6f49b99d0c224f84850f55ecab`). ZIP
integrity, safe paths, all seven manifest hashes, helper binding, AMD64 PE32+
metadata/imports, exact head and parent, all 27 packaged source/text comparisons,
and the embedded Classic M3U fix passed. All three release binaries match Run 318
byte-for-byte. The verifier, JSON report, and package are retained under
`outputs/`.

This closes the exact-head CI and package-provenance milestone, not live retail
acceptance. Runtime provider selection and decoder-to-playback ownership,
complete capture attribution through track/ad/DJ/interstitial transitions,
callback drain and synchronized shutdown, exact-instance skip, stalled-playback
recovery, and the Classic Generate M3U menu/save-dialog flow remain unverified.
Native podcast MP3 publication and saved-recording metadata refresh remain
disabled pending ownership, provenance, completeness, preservation, and lifecycle
evidence. Spotify 1.3.10 still lacks an exact DLL audit; 1.3.11 and 1.3.12 remain
unsupported. PR #64 remains open and unmerged; live installation and official
release remain separate gates.

## November 30 run 318: exact-head CI and independent package verification

PR-head commit `db7cfe145de851085607aeb8906068668ac84de9` (parent
`d3e28f4421e919b675e26904c3e359001e443da3`) passed all four jobs in
[CI run 318](https://github.com/wefalltomorrow/Soggfy/actions/runs/46443941151):
native tests, two seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15392780972 (3,361,135
bytes; SHA-256
`2f19c3c587477f92273a478584cf33df6cd8085a9d44f2b86dc1d6253a5254f9`), containing
the 3,363,804-byte RC88 package (SHA-256
`8788365e4b0d1bd684001521e04943c86b4e4617266515f514d9af4653719ad3`). ZIP integrity,
safe paths, all seven manifest hashes, helper binding, AMD64 PE32+ metadata and
imports, exact head and parent, all 27 packaged source/text comparisons, and
the embedded Classic M3U fix passed. All three packaged release binaries match
Run 317 byte-for-byte: `version.dll` and `Launcher/Soggfy.dll` SHA-256
`9c665ad05b17961158779e78ce4475b5a6f2fae4bd45f02801821274c0176214`; launcher
SHA-256 `2e1ec04508c7ce627f9ff08b88b0328ccf0f56f3cb99b0f535eab544cbfd3cf0`.
Run 318 changes packaged documentation only. The independent verifier, JSON
report, and workflow artifact/package are retained under `outputs/`.

This run confirms CI and package provenance, not live retail acceptance. The
pinned Spotify 1.3.1.234 runtime evidence still does not establish the selected
native provider, decoder-to-playback ownership, complete attribution through
track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown,
exact-instance skip, stalled-playback recovery, or the Classic Generate M3U
menu/save-dialog flow. Native podcast MP3 publication and saved-recording
metadata refresh remain disabled pending ownership, provenance, completeness,
preservation, and lifecycle evidence. Spotify 1.3.10 lacks an exact DLL audit;
1.3.11 and 1.3.12 remain unsupported after static signature checks. The public
RC88 prerelease has not been updated with this candidate. PR #64 remains open
and unmerged; live installation, merge, and official release remain separate
gates.

## November 30 run 317: paused-clock fix, CI/package verification, and live trace

PR-head commit `d3e28f4421e919b675e26904c3e359001e443da3` (parent
`c79fd26eff2c6a655579dc5185b36c466b19ace4`) passed all four jobs in
[CI run 317](https://github.com/wefalltomorrow/Soggfy/actions/runs/46429274599):
native tests, two seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15385033940 (3,360,281
bytes; SHA-256
`544b1985ea10dfdab49b35865c5ebc337cbadd79a7c242595ef175adf734c4df`), containing
the 3,362,951-byte RC88 package (SHA-256
`939b8eff6ce389c9056e01536fc73768491c404cd26806ac46569c3a9109273f`). ZIP integrity,
safe paths, all seven manifest hashes, helper binding, AMD64 PE32+ metadata and
imports, exact head and parent, all 27 packaged source/text comparisons, and
the embedded Classic M3U fix passed. The Soggfy DLL changed as expected for the
paused-clock completion fix; the launcher executable stayed byte-identical.
Verification is preserved in `outputs/verify_run317_independent.py`,
`outputs/Soggfy-run317-package-evidence.json`, and the run-317 artifact/package
under `outputs/`.

The installed Soggfy DLL matches Run 317 (SHA-256
`9c665ad05b17961158779e78ce4475b5a6f2fae4bd45f02801821274c0176214`). The installed
Spotify DLL is the pinned Windows x64 1.3.1.234 build (42,852,224 bytes; SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`). The supplied
Soggfy.log through November 30 14:38:54 UTC records 57 listen completions and
51 successful publications. Diagnostics through 14:41:13 UTC contain 800 media
samples, 782 active samples with exact identity, 208 decoder-progress probes,
and six samples marked ready. A near-end paused-clock case for Time Adventure
was counted complete with the raw clock about 994 ms behind duration; its
existing MP3 had a different identity, so conversion was refused and the native
Ogg was retained. Other mismatched existing outputs were likewise protected.
The trace also records 14 invalid Ogg page-sequence rejections. These results
show active capture and successful publication on the pinned client, but do not
establish decoder-to-playback-instance ownership or correctness for every
captured stream.

The latest Classic queue diagnostic reported 51 queryable upcoming items but
zero matches. This does not prove the old Classic Generate M3U menu and save
dialog work. Provider selection, page-to-playback association, callback drain
and synchronized shutdown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, stalled-playback recovery, and the live Classic save
dialog remain open. The latest live trace did not provide the required ad/DJ,
shutdown, or exact-skip scenarios. Spotify 1.3.10 remains unaudited against an
exact DLL; 1.3.11 and 1.3.12 remain statically unsupported. PR #64 remains open
and unmerged. The public RC88 prerelease has not been updated with this Run 317
candidate; live installation/restart, merge, and official release remain
separate gates.

## November 30 run 309: exact-head CI and independent package verification

PR-head commit `ccfc7c2f3abb0d894ad70b429665eec5e0dc92f6`, parented by
`717fa045c461b79ea5f595af05e39204e6bd86b6`, passed all four jobs in
[CI run 309](https://github.com/wefalltomorrow/Soggfy/actions/runs/46375967795):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns, and
Windows regression/build/package checks.

Independent verification passed for Actions artifact 15357201434 (3,354,969
bytes; SHA-256
`b34f9fc73d89ced59282d904555eda792642abedc24e353726ed0fb1379742b2`), which
contains the 3,357,384-byte RC88 package (SHA-256
`9193914ea438a146b95bdea5c7e6fc2bb027ae4c83e1ec0899d3147725189e94`). Checks
covered outer and inner ZIP integrity, safe paths, all seven manifest hashes,
required files, validation-helper binding, AMD64 PE32+ metadata/imports, exact
source head and parent, all 27 packaged source/text comparisons, and the
embedded Classic M3U fix. All three release binaries match run 308 byte-for-byte.
The parent-to-head changes are documentation-only. The verifier, evidence
report, workflow artifact and extracted RC88 package are retained in
`outputs/verify_run309_independent.py`,
`outputs/Soggfy-run309-package-evidence.json`,
`outputs/Soggfy-Windows-x64-run309.zip`, and
`outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run309.zip`.

This confirms CI and package provenance for the PR head; it does not add newer
Spotify client support or establish live capture identity/lifecycle behavior.
The unresolved run-307 versus run-308 binary difference remains documented
above. PR #64 remains open and unmerged; live installation, merge and official
release remain separately gated.

## November 30 run 308: exact-head CI and independent package verification

PR-head commit `717fa045c461b79ea5f595af05e39204e6bd86b6`, parented by
`abf41287e6cd7ea10f9715629615b5625340040a`, passed all four jobs in
[CI run 308](https://github.com/wefalltomorrow/Soggfy/actions/runs/46371985763):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns, and
Windows regression/build/package checks.

Independent verification passed for Actions artifact 15355403284 (3,354,329
bytes; SHA-256
`97f63b17870b25e3247e28a8526436730da9112763426019313efa17af9a80e8`), which
contains the 3,356,734-byte RC88 package (SHA-256
`df5c1e13c35de98c26ccb45b6dda2639b99f09ccd6b57e609e623489c6f046a2`). Checks
covered outer/inner ZIP integrity, safe paths, all seven manifest hashes,
required files, validation-helper binding, AMD64 PE32+ metadata/imports, exact
source head and parent, all 27 packaged source/text comparisons, and the
embedded Classic M3U fix. The version DLL and launcher hashes are recorded in
`outputs/Soggfy-run308-package-evidence.json`.

The run-308 release binaries differ from run 307 even though both packages
record the same GCC 16.2.0 and binutils 2.47.20260726 version strings. The
workflow updates the MSYS2 package set, while BUILDINFO does not record exact
package revisions. The available evidence does not establish which build input
caused the difference. This discrepancy is retained for investigation; it is
not hidden by the package-integrity result. The package is a verified CI
candidate, not an official release. Evidence is retained in
`outputs/verify_run308_independent.py` and
`outputs/Soggfy-run308-package-evidence.json`.

A read-only workstation recheck on November 30 found Spotify was not running.
The installed client at `%APPDATA%\Spotify\Spotify.dll` is still version
1.3.1.234 (42,852,224 bytes; SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`). This
is the pinned build, not one of Floggfy's 1.3.10.2586, 1.3.11.2657 or
1.3.12.2778 targets. No newer-client Soggfy runtime trace is available.

## November 30 run 307: compatibility boundary and independent package verification

PR-head commit abf41287e6cd7ea10f9715629615b5625340040a, parented by
530388b2953a81ae63f4e2cfa39eda0db206efdb, passed all four jobs in
[CI run 307](https://github.com/wefalltomorrow/Soggfy/actions/runs/46368608086):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns, and
Windows regression/build/package checks.

Independent verification passed for Actions artifact 15354426708 (3,356,019
bytes; SHA-256
6d94bf3fbe4cd8f50a685d1f577da3b5982980cfc8f962396d1704fde362262a), which
contains the 3,358,244-byte RC88 package (SHA-256
7470a6c8baf0f039202536cf827cf4fda3fea5aa7749e7ff6c5791c80f234518). Checks
covered outer/inner ZIP integrity, safe paths, all seven manifest hashes,
required files, validation-helper binding, AMD64 PE32+ metadata/imports, exact
source head and parent, all 27 packaged source/text comparisons, and the
embedded Classic M3U fix. All three release binaries match the independently
verified run-306 package byte-for-byte. Evidence is retained locally in
outputs/verify_run307_independent.py and
outputs/Soggfy-run307-package-evidence.json. This is a verified CI candidate,
not an official release. The newer Spotify client boundary and remaining
runtime evidence requirements are recorded below and in
SPOTIFY_COMPATIBILITY.md.

## November 30 run 306: exact-head CI and independent package verification

PR-head commit `530388b2953a81ae63f4e2cfa39eda0db206efdb`, parented by
`f1281cf678e52189968323e73393bddc19cab2d1`, passed all four jobs in
[CI run 306](https://github.com/wefalltomorrow/Soggfy/actions/runs/46354850297):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns, and
Windows regression/build/package checks.

Independent verification passed for Actions artifact 15348702321 (3,355,235
bytes; SHA-256
`f48fe48e85244f21bb8dc60d20dfddef6b07031e45ae5aec29789bff18addc14`), which
contains the 3,357,415-byte RC88 package (SHA-256
`659a220cb68a3aeb57e751354c3756da6a15b795c2b9285d429328a3cef1d623`). The
checks covered outer/inner ZIP integrity, safe paths, all seven manifest hashes,
required files, validation-helper binding, AMD64 PE32+ metadata/imports, the
exact source head and parent, all 27 packaged source/text comparisons, and the
embedded Classic M3U fix. All three release binaries match the independently
verified run-305 package byte-for-byte; the run-306 parent-to-head change is
documentation-only. Evidence is retained in
`outputs/verify_run306_independent.py` and
`outputs/Soggfy-run306-package-evidence.json`. This is a verified CI candidate,
not an official release.

## November 30 Floggfy v1.4.2 and newer Spotify client evidence

Floggfy v1.4.2 (tag commit
`e6bd69dfc2cfedf70e5043d138a39d6ae16d49fa`) is the newest release checked on
November 30. Its release notes report hook/startup checks across Spotify
1.2.97.270, 1.3.10.2586, 1.3.11.2657 and 1.3.12.2778, with the stated replay
and launcher-helper limits recorded in
`FLOGGFY_20261130_REVIEW.md`. That is upstream evidence only. Soggfy's pinned
Spotify binary remains 1.3.1.234.g59d6bf59; no exact newer-client DLL or
Soggfy runtime trace is available in this workspace. Its playback-speed hook
therefore remains restricted to the pinned, separately validated build, and
newer builds fail closed. Capture hook discovery is not promoted to those
clients until their exact binaries, unique target discovery, ABI checks and
live Soggfy capture/lifecycle evidence are available. See
`SPOTIFY_COMPATIBILITY.md` for the matrix and required evidence.

## November 30 latest submitted live trace

The supplied Soggfy.log records 43 listen_complete and 43 publish intents/
destinations, followed by 42 publish_done and 42 finished events. It also records
12 rejected incomplete Ogg streams. The November 29 09:18:30 UTC completion for
Tropical Bleyage — “Mala - Original Mix” has no finish event. Its 8,832,047-byte
native Ogg remains beside a 3,670,016-byte
.soggfy-converting-2992-1.mp3 temporary file. A read-only FFmpeg decode check
reported “invalid new backstep -1”; the temporary file is incomplete and was
not published. The process had exited by inspection. The logs do not establish
why it stopped, so this is recorded as an interrupted conversion, not proof of
a particular crash cause. The native original was preserved.

The same log records Alex Farell — “All Night Long” publication completing
four seconds after Skazi — “Hit 'N' Run” started. This supports completed
publication across a track transition. It does not bind decoder pages to the
sampled playback instance. The installed Soggfy DLL was rechecked and matches
the run-294 functional package (SHA-256
1e57b86f4b49872651b1000b93b9c7e7b5abfe5e1f44de712b967ea3a32239c9). The
pinned Spotify 1.3.1.234 Spotify.dll matched its pinned artifact in the
November 29 identity check (42,852,224 bytes; SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f); this
establishes file identity only.

Diagnostics end at 2026-11-30 04:07:50 UTC. They contain 4,106 media samples,
all reporting playing=0, exact_identity=1, ready=0, and active=0; all 1,059
decoder probes report no calls. The 76 Classic queue queries all report
queryable=0 and matched=0. Thus the newest diagnostic interval contains no
active playback/capture sample and no usable queue match. It cannot establish
provider selection, decoder-to-playback attribution, callback drain and
synchronized teardown, ad/DJ/interstitial isolation or transitions, exact-
instance skip, or post-fix Classic Generate M3U/save-dialog acceptance. These
remain runtime evidence requirements. Native MP3 publication and saved-
recording metadata refresh remain disabled pending ownership, provenance,
completeness, preservation, and lifecycle proof. No cleanup or retry was
performed on the user's retained native audio or interrupted intermediate.

## November 30 run 305: exact-head CI and independent package verification

PR-head commit `f1281cf678e52189968323e73393bddc19cab2d1`, parented by
`1f0088f74cb11b41527f7dc46883fe65f2852615`, passed all four jobs in
[CI run 305](https://github.com/wefalltomorrow/Soggfy/actions/runs/46352456783):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns,
and Windows regression/build/package checks. The Windows job covered script
parsing, media observer behavior, conversion/library-status maintenance,
publication/settings/logging/metadata/quality, the x64 DLL build, and package
validation.

Independent verification passed for Actions artifact 15347805650 (3,354,751
bytes; SHA-256
`d6df5cf05ea54e0c716d3e90e98344bf9a507ed5e0c8d6c640b6c5bdb5799961`), which
contains the 3,356,934-byte RC88 package (SHA-256
`2e1fdfa29e3ab5c8026f1c1e9e0593d82f60cdd871cad5cd19b8a74147b2d499`). Checks
covered outer/inner ZIP integrity, safe paths, all seven manifest hashes,
required content, validation-helper binding, AMD64 PE32+ metadata/imports,
the exact source head and parent, and all 27 packaged source/text comparisons.
The embedded Classic M3U fix is present, and all three release binaries match
the independently verified run-294 functional package byte-for-byte. The
run-305 parent-to-head changes are documentation-only. The verifier and report
are retained locally in `outputs/verify_run305_independent.py` and
`outputs/Soggfy-run305-package-evidence.json`. This package is a verified CI
candidate, not an official release.

## November 29 run 297: exact-head CI and independent package verification

The current PR head, fdf4ffabe6e96f83e188becd86b3460252387e69, passed all
four jobs in [CI run 297](https://github.com/wefalltomorrow/Soggfy/actions/runs/46270196242):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. The Actions artifact (ID 15313718707) is
3,351,731 bytes (SHA-256
40e88406db07139a437909441c8ba8f00c5a12f00f6133575c6d322edb8d5815) and
contains the 3,353,946-byte RC88 package (SHA-256
ba4a6b4bca5d25490b365530c0be5a453e332f85dea1e7439f8fb5a4f5c8daaf).
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required content, validation-helper binding, AMD64
PE32+ imports, exact head/parent checks, and all 27 packaged source/text
comparisons. All three release binaries match run 294 byte-for-byte. The
functional source tested in run 294 is unchanged; run 297 covers later
documentation-only commits. Evidence is preserved in
outputs/verify_run297_independent.py and
outputs/Soggfy-run297-package-evidence.json. This CI candidate is not an
official release.

## November 29 run 294: code CI and independent package verification

Functional source commit d5d23b4a2e13fe4dd012c617ab5b3355b351900c passed all
four jobs in [CI run 294](https://github.com/wefalltomorrow/Soggfy/actions/runs/46261662581):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. The Actions artifact (ID 15310712385) is
3,349,276 bytes (SHA-256
b9aca31b6d5f75e95dac139eccf16c7ad3a33a11662eb766d98ad459cc647a04) and
contains the 3,351,584-byte RC88 package (SHA-256
c1e67999396a70b97f58c30d6c5af0505d268b67a810170afa27521ea70a248a).
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required-content and validation-helper binding, AMD64
PE32+ import checks, exact source-head/parent checks, and all 27 packaged
source/text comparisons. Evidence is preserved in
outputs/verify_run294_independent.py and
outputs/Soggfy-run294-package-evidence.json. The package is a CI candidate,
not an official release. The current PR head's subsequent changes are
documentation-only; the functional source tested by run 294 is unchanged.

## November 29 live trace refresh through 13:27 UTC

Read-only file identity checks found the installed Soggfy version.dll at
2,397,083 bytes with SHA-256
1e57b86f4b49872651b1000b93b9c7e7b5abfe5e1f44de712b967ea3a32239c9,
matching the run-294 package. The installed pinned Spotify 1.3.1.234
Spotify.dll is 42,852,224 bytes with SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f,
matching the pinned client artifact. These are binary identity checks; the
previous module inspection also observed Spotify loading the installed Soggfy
DLL, but neither check proves provider or playback-instance compatibility.

At the latest snapshot, Soggfy.log was 77,838 bytes and last modified at
13:27:10 UTC; Soggfy-diagnostics.log was 1,220,609 bytes and last modified
at 13:27:13 UTC. The logs contain 26 listen_complete, 25 publish_done,
and 12 ogg_rejected events. Diagnostics contain 808 media samples: all
808 report exact_identity=1, 806 report playing=1, and four report ready=1.
The latest sample is Echosmith — “Cool Kids,” playing with exact identity and
not yet ready at 212.873/215.878 seconds.

Since 13:05 UTC, Redbone — “Come and Get Your Love,” Zara Larsson — “Lush
Life,” Moog — “Ninety Nein,” and Sesto Sento — “My Trip To Fantasy — Mandragora
Remix” each reached listen_complete and publish_done. The last Ogg ended at
13:23:37, Sesto Sento completed at 13:23:39, Echosmith started at 13:23:40,
and Sesto Sento's MP3 publication completed at 13:23:44. This is positive
evidence that complete publication can finish across a track change. The logs
still do not carry one shared playback-instance identifier through media
sampling and decoder-page ownership, so they cannot prove that each queued
decoder stream belongs to the sampled playback instance. The sequence-incomplete
“Cry for You” stream was rejected; sequence validation must remain strict.

## Remaining runtime acceptance evidence

The source milestones for compatible capture/Classic routing, maintenance
transactions, bounded watch scans, playlist-save acknowledgements, diagnostics,
and sanitizer/package coverage are implemented and covered by run-294 CI and
package verification. The live evidence still does not establish native
provider selection, decoder-to-playback attribution, callback drain and
synchronized teardown, ad/DJ/interstitial isolation and transitions, or
exact-instance skip. Live acceptance of the post-fix Classic Generate M3U menu
and save dialog also remains outstanding; the earlier UI check presented the
modern /index.html route, where the Classic-only action was unavailable.
Native MP3 publication and saved-recording metadata refresh remain disabled
pending ownership, provenance, freshness, completeness, replacement-preservation,
and lifecycle evidence. Live installation, PR merge, and official release
remain separate gates.

## November 29 run 292: exact-head CI and independent package verification

PR-head commit `24d803d33541b0bfd315074f5bb83d22d8b12221`, parented by
`0fc997b58162fc0ba2be8d9807565c76f3361905`, passed all four jobs in
[CI run 292](https://github.com/wefalltomorrow/Soggfy/actions/runs/46251780793):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/package checks. Artifact 15307270051 is 3,348,515 bytes (SHA-256
`3826d05dba5557a5dface7318ffe5c0f8950e051141f930f7297254eef1ec93e`) and
contains the 3,350,760-byte RC88 package (SHA-256
`a021f7dd4f479d59a0bc643372b23a70190d3cc832a04403a563fcfd0a5fd632`).
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required content, validation-helper binding, AMD64/PE32+
import checks, exact head/parent checks, and all 27 packaged source/text
comparisons. All three release binaries match run 291. Evidence is preserved in
outputs/verify_run292_independent.py and
outputs/Soggfy-run292-package-evidence.json. This artifact was not installed or
published as a release.

The installed Soggfy DLL and pinned Spotify 1.3.1.234 DLL still match the
recorded package/client hashes. A fresh REA provider check found Ghidra
unconfigured, Hopper unsupported on Windows, and IDA unconfigured. Existing
hash-pinned Capstone audits remain static evidence; they do not establish active
provider selection, decoder-to-playback association, callback drain or
synchronized teardown, ad/DJ/interstitial isolation, or exact-instance skip.
The latest supplied trace still ends with an incomplete temporary MP3 and no
`publish_done`; the post-fix Classic Generate M3U menu/save-dialog flow also
needs live acceptance. Native MP3 publication and saved-recording metadata
refresh remain disabled. Live installation/restart, PR merge, and official
release remain separate gates.

## November 29 run 291: exact-head CI and independent package verification

Documentation-only commit 0fc997b58162fc0ba2be8d9807565c76f3361905, parented
by documentation commit f28e3c99ceafc0ab7dde9ce8f8fbe7cd685fd4be, passed all
four jobs in [CI run 291](https://github.com/wefalltomorrow/Soggfy/actions/runs/46250153861):
native tests, both seeded sanitizer campaigns, and Windows release/package checks.
Artifact 15306202639 is 3,347,886 bytes (SHA-256
19589cf37e68587b2ebd75831c95bc3bbe50385e69d48cb7a3040a162613fe2a) and contains
the 3,350,131-byte RC88 package (SHA-256
277584e6df2a7a60a8cdeffeeb89dbf9d959619598bd165cc574f006cad32805). Independent
verification passed outer and inner ZIP integrity, safe paths, all seven
manifest hashes, required contents, AMD64/PE32+ import checks, and all 27
packaged source/text comparisons against the exact head and parent. All three
release binaries match run 290. Evidence is preserved in
outputs/verify_run291_independent.py and
outputs/Soggfy-run291-package-evidence.json. This artifact was not installed or
published as a release.

## November 29 run 290: PR-head CI and independent package verification

Documentation-only PR-head commit f28e3c99ceafc0ab7dde9ce8f8fbe7cd685fd4be,
parented by functional source commit 7e981f1c3849782f25cec56a00c20129b125730a,
passed all four jobs in [CI run 290](https://github.com/wefalltomorrow/Soggfy/actions/runs/46248335404):
native tests, both seeded sanitizer campaigns, and Windows release/package checks.
Artifact 15305766031 is 3,347,268 bytes (SHA-256
64ba70f0b5bf2447d67accafe1b2f28d90d7e56e14d55c576bc216fef5a08a24) and contains
the 3,349,438-byte RC88 package (SHA-256
d675fafd36773b76837bd16a10ff4083afc86a94bc5f79f1298c8cf5e8b2288b). Independent
verification passed both ZIP integrity checks, safe paths, all seven manifest
hashes, required contents, AMD64/PE32+ import checks, and all 27 packaged
source/text comparisons against the exact head and parent. The release DLL and
both launcher binaries are byte-identical to run 289. Reproducible evidence is
in outputs/verify_run290_independent.py and
outputs/Soggfy-run290-package-evidence.json. This artifact was not installed or
published as a release.

## November 29 run 289: near-end transition fix and verified package

The submitted trace showed a track ending at 318 seconds with a paused sample
at 317.606 seconds, followed by a new identity 394 ms later. The old 300 ms
terminal-position allowance rejected that completion. Commit
7e981f1c3849782f25cec56a00c20129b125730a raises the bounded allowance to
500 ms; regressions accept the observed 394 ms transition and still reject a
pause with 600 ms remaining. The focused and full Windows native regression
tests pass.

The exact PR-head commit passed all four jobs in [CI run 289](https://github.com/wefalltomorrow/Soggfy/actions/runs/46244562941): native tests, both seeded sanitizer campaigns, and Windows release/package checks. Artifact 15302849619 is 3,346,484 bytes (SHA-256 b71b2c8495084ad34a04e435074b3b9ff7c859dcd2cde051bc3ccc06acf11e7a) and contains the 3,348,666-byte RC88 package (SHA-256 7742797fb0581af27ace7368cf36e20b19ac3193534a78ad2f26044512b080e9). Independent verification passed ZIP integrity, safe paths, all seven manifest hashes, required content, AMD64/PE32+ import checks, and all 27 packaged source/text comparisons against the exact head and parent. Evidence is preserved in outputs/verify_run289_independent.py and outputs/Soggfy-run289-package-evidence.json.

## November 29 pinned-client identity and runtime trace

At read-only inspection, the installed version.dll matched the run-289 package (SHA-256 de0dfb39db3f84bbebc56ccbe28db25ae4ddc520e1d5c5b4f67e91b17d096a94). The installed pinned Spotify 1.3.1.234 Spotify.dll was 42,852,224 bytes with SHA-256 210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f, matching the pinned artifact. These checks establish binary identity only.

The submitted logs record 19 listen_complete events, 18 publish_done events, and 10 rejected incomplete Ogg streams. Diagnostics contain 1,310 media samples: 1,177 report playing=1, all report exact_identity=1, and five report ready=1. For Mala - Original Mix, the log records ready=1 active=1 at completion and a transition to Stimuli - Original Mix. Its native Ogg remains, but conversion stopped before publish_done: the folder contains a 3.67 MB .soggfy-converting-2992-1.mp3 beside the 8.8 MB Ogg, and process 2992 was no longer running when checked. The temporary MP3 is incomplete and is not a published recording.

This trace supports active identity sampling and some ready captures, while also showing a conversion that did not finish. It does not prove the selected provider, decoder-to-playback association, callback drain or synchronized teardown, isolation across ad/DJ/interstitial transitions, or exact-instance skip. The router-aware Classic M3U route is covered by CI, but live menu visibility and save-dialog acceptance after that fix remain unverified. Production native MP3 publication and saved-recording metadata refresh remain disabled pending ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. Further live installation, PR merge, and official release remain separate gates.

## November 29 run 284 verification and submitted runtime-log review

PR-head commit `cf7e41bf4e57a184890a6ffbffd58bf1d8a24350` passed all four jobs in [CI run 284](https://github.com/wefalltomorrow/Soggfy/actions/runs/46220497566): native tests, both seeded sanitizer campaigns, and Windows release/package checks. GitHub artifact `15294382521` is 3,344,459 bytes (SHA-256 `6d9879bb66d04d254b2785622c4486bb687245bfbfa2de70a2639a87e8964da2`) and contains the 3,346,556-byte RC88 package (SHA-256 `61f1f2ce7ac5e01234b9e93435413cc75d74f78171972c1dffdbbd0463128f31`). Independent verification passed outer and inner ZIP integrity, safe paths, all seven manifest hashes, required content, validation-helper binding, AMD64 PE32+ import checks, and all 27 packaged source/text comparisons against the exact head and parent. Evidence is preserved in `outputs/verify_run284_independent.py` and `outputs/Soggfy-run284-package-evidence.json`. Run 284 is documentation-only relative to run 282; its release DLL and launcher binaries are byte-identical, and run 282 remains the runtime test candidate.

The active installed version.dll is 2,394,523 bytes and SHA-256 `b247df28755d2d593bba79e73d9aff590d762e7182e311215c7a8e28a826052d`, exactly matching version.dll inside `outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run279.zip`. The installed Spotify 1.3.1.234 client DLL remains 42,852,224 bytes with SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching the pinned artifact. These establish file identity only.

The supplied Soggfy.log records eight listen_complete -> publish -> publish_done -> finished pipelines: Pleiadians — Alcyone, DRYVE — Looker, PYLOT — Alice, The Infinity Project — Stimuli — Astral Projection Remix, Total Eclipse — Aliens, Boombox Cartel — B2U — Extended Mix, Etnica — Vimana, and Rod Stewart — Da Ya Think I’m Sexy? It also records five rejected sequence-incomplete streams: Together on the Apex (28), Demention (6), My Love (15), Calabria 2007 — Radio Edit (17), and The Sweet Escape (690). Breathe and Don’t You Worry Child have end-of-stream records without a publish record. Strict Ogg sequence validation remains necessary to reject incomplete output; the observed successful pipelines do not establish that each output belongs to the active Spotify playback instance.

The supplied diagnostics contain 1,622 media samples, all playing=0; there is no active playing=1 sample in those files. They also report a 2,256-file disk index and a 16-track queue query with zero matches. A distinct earlier live observation matched the current track with playing=1 and exact_identity=1, but reported ready=0. Taken together, evidence still does not establish ready active capture, provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation or transitions, exact-instance skip, or end-to-end capture attribution.

The run-279 test installation and Spotify restart were performed. That live build did not show Generate M3U in the tested menus; run 280 subsequently added router-aware playlist/album route detection and CI tests. The post-fix menu and save-dialog flow have not been confirmed in live Spotify. Production native MP3 publication and saved-recording metadata refresh remain disabled pending ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. PR merge and official release remain separate gates.

## November 29 identity recheck and run 282 CI/package verification

The installed Spotify 1.3.1.234 DLL was checked read-only on November 29, 2026:
42,852,224 bytes and SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`,
matching the pinned client artifact. This is file-identity evidence only; it does
not establish provider selection or runtime capture compatibility.

Exact PR-head commit `b464414d02ba18af24faed9f516d60af4b5dd4e1` passed all four
jobs in [CI run 282](https://github.com/wefalltomorrow/Soggfy/actions/runs/46139626222):
native tests, both seeded sanitizer campaigns, and the Windows x64
release/package job. GitHub artifact `15260684071` is 3,342,503 bytes with
SHA-256 `456302ea8d39ad6ca139291906631a894ea9c447fbe3ac98ec6612b8146e02b7`;
it contains the 3,344,608-byte RC88 package with SHA-256
`01494bdf6d205e20f29000f1d059203bf4e48f89b5a1e9338ab9cee20410b6ad`.

Independent verification passed outer and inner ZIP integrity and safe paths,
all seven manifest hashes, required content, validation-helper digest binding,
AMD64 PE32+ and import checks, and all 27 packaged source/text comparisons
against the exact PR head and parent. The reproducible verifier and report are
`outputs/verify_run282_independent.py` and
`outputs/Soggfy-run282-package-evidence.json`. This verifies CI and package
provenance, not runtime provider selection, callback completion and synchronized
teardown, decoder-to-playback association, ad/DJ/interstitial isolation and
transitions, exact-instance skip, complete capture attribution, or the live
Classic save-dialog flow. Production native MP3 publication and saved-recording
metadata refresh remain disabled pending the specified runtime evidence. Live
installation, PR merge, and official release remain separately gated.

## November 28 CI run 281 and independent RC88 package verification

Exact PR-head commit `59afbcc54791882220767f33dcecde296161ee66` passed all four jobs in [CI run 281](https://github.com/wefalltomorrow/Soggfy/actions/runs/46137448208): native tests, both seeded sanitizer campaigns, and the Windows x64 release/package job. GitHub artifact `15260643116` is 3,342,299 bytes with SHA-256 `fee78ce84d15c902d5e1e80b31bdb48052de3935450932c1e6ee570b58c8bd6e`; it contains the 3,344,393-byte RC88 package with SHA-256 `d327adbc2b1ea7f22bf56f9dc6d16adc17c23f104ee1d0ebf5da6cb441c408a3`.

Independent verification passed outer/inner ZIP integrity and safe paths, all seven manifest hashes, required content, validation-helper digest binding, AMD64 PE32+ and import checks, and all 27 packaged source/text comparisons against the exact PR head and parent. The reproducible verifier and report are `outputs/verify_run281_independent.py` and `outputs/Soggfy-run281-package-evidence.json`. The package is attached to the existing [RC88 prerelease](https://github.com/wefalltomorrow/Soggfy/releases/tag/v3.0.0-rc.88) as `Soggfy-v3.0.0-rc.88-Windows-x64-run281.zip` (asset ID 804293148).

This establishes CI and package provenance, not live Spotify compatibility. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, complete-attribution capture, and saved-recording metadata refresh remain unresolved. Production native MP3 capture and metadata refresh remain disabled. Live installation, PR merge, and official release remain separate gates.

## November 28 CI run 280 and independent RC88 package verification

PR-head commit `ea74873503b714b6c442cac441f25bab2e824988` (parent `2011cd1f93fbbcb90ff50e7b0a98686cb3381d97`) passed all four jobs in [CI run 280](https://github.com/wefalltomorrow/Soggfy/actions/runs/46018833226): native tests, both seeded sanitizer campaigns, and the Windows x64 release/package job. GitHub artifact `15207174542` is 3,340,688 bytes with SHA-256 `a083b988957afc3fce503fe8bee21ff87ad271ae068351522647445ee4aee039`. It contains the 3,342,749-byte RC88 package with SHA-256 `7797ea61ca1f6e077f2b329bc718631340d69d6dcc18352e53348dda08ff6278`.

Independent verification passed outer/inner ZIP integrity and safe paths, all seven manifest hashes, required content, validation-helper digest binding, AMD64 PE32+ and import checks, and all 27 packaged source/text comparisons against the exact PR head and parent. The reproducible verifier and report are `outputs/verify_run280_independent.py` and `outputs/Soggfy-run280-package-evidence.json`. This verifies build and package provenance; it does not establish live Spotify compatibility.

The pinned Spotify DLL was rechecked read-only on November 28: 42,852,224 bytes and SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`. The installed Soggfy `version.dll` still matches the run-279 build (SHA-256 `b247df28755d2d593bba79e73d9aff590d762e7182e311215c7a8e28a826052d`); run 280 was not installed. Spotify was not running during this read-only check. Identity confirmation is not runtime compatibility evidence.

Run 280 includes router-aware Classic playlist/album context detection and its native unit tests. It remains CI-verified only: the Generate M3U menu and save-dialog flow have not been retested in live Spotify. The supplied logs and diagnostics remain inconclusive for native-capture acceptance: paused diagnostics cannot prove active-sample completion, and the one recorded active exact-identity sample is not ready; several rejected or incomplete streams lack publish records. Do not relax strict Ogg sequence rejection or enable native MP3 publication from this evidence. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, complete-attribution capture, and saved-recording metadata refresh remain unresolved. Production native MP3 capture and metadata refresh remain disabled. Live installation, merge, and official release remain separate gates.

## November 27 CI run 273 and independent RC88 package verification

Exact PR-head source commit `20035afb012925bc2a8dc9a10ef865545f88d6e7` (parent `f79e378818ab60b38ef19b1eaa5687222d63dab1`) passed all four jobs in [CI run 273](https://github.com/wefalltomorrow/Soggfy/actions/runs/45970500704): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/diagnostics tests, x64 release build, and package checks. GitHub artifact `15184919221` is 3,332,789 bytes with SHA-256 `67d6c1c1889c20a0d22663a2b3249563bd742b656858b39a558786164efee739`; its 3,334,820-byte RC88 package has SHA-256 `f081f2baed2fbbbcc92f18c4cb7317e89bdcd2b183d893859f8e114239a9698a`.

Independent verification passed outer and inner ZIP integrity and safe paths, all seven manifest hashes, required files, helper digest binding, AMD64 PE32+ and import checks, and all 27 packaged source/text comparisons against the exact commit and parent. The release DLL, launcher, and validation worker are byte-identical to the independently verified run-272 package. The verifier, report, artifact, and package are preserved under `outputs/` as `verify_run273_independent.py`, `Soggfy-run273-package-evidence.json`, `Soggfy-run273-artifact.zip`, and `Soggfy-v3.0.0-rc.88-Windows-x64-run273.zip`.

The run-273 package has been uploaded to the existing public RC88 prerelease as asset `Soggfy-v3.0.0-rc.88-Windows-x64-run273.zip` (asset ID 799809497). This is a prerelease candidate, not an official release. Run 273 verifies CI and package provenance, not pinned-client runtime compatibility. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live Spotify installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending the required ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 272 and independent RC88 package verification

Exact PR-head commit `f79e378818ab60b38ef19b1eaa5687222d63dab1` (documentation-only parent `7e3d8eb25bb2fc203f5193927274ee8721b632ab`) passed all four jobs in [CI run 272](https://github.com/wefalltomorrow/Soggfy/actions/runs/45967978993): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/diagnostics tests, x64 release build, and package checks. GitHub artifact `15184187831` is 3,332,606 bytes with SHA-256 `79ace462b841aaed547f013fea4909dc345aacbf114a5d7249b9bd1d65d55e1`; its 3,334,635-byte RC88 package has SHA-256 `4aa7b7dd55e45c7aed0ac9679f6c9a975fe9148263cc011a6eec018920ed544e`.

Independent verification passed outer and inner ZIP integrity and safe-path checks, all seven manifest hashes, required content, helper digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged source/text files against the exact PR head and parent. The release DLL, launcher, and validation worker are byte-identical to the independently verified run-271 package. The verifier, report, artifact, and package are preserved under `outputs/` as `verify_run272_independent.py`, `Soggfy-run272-package-evidence.json`, `Soggfy-run272-artifact.zip`, and `Soggfy-v3.0.0-rc.88-Windows-x64-run272.zip`.

Run 272 verifies CI and package provenance, not pinned-client runtime compatibility. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 271 and independent RC88 package verification

Exact PR-head commit `7e3d8eb25bb2fc203f5193927274ee8721b632ab` passed all four jobs in [CI run 271](https://github.com/wefalltomorrow/Soggfy/actions/runs/45964917414): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/diagnostics tests, x64 release build, and package checks. GitHub artifact `15183082834` is 3,332,418 bytes with SHA-256 `b3b84e389f11dfc997d2dd51ac481ef500eadde04dc6a5f8ba873896d66ce485`; its 3,334,454-byte RC88 package has SHA-256 `a0b53efa26a58f9af81387fefd454bea5713e6d1666ba4ce797d72edc0a1f666`.

Independent verification passed outer and inner ZIP integrity and safe-path checks, all seven manifest hashes, required content, helper digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged source/text files against the exact PR head and parent. The release DLL, launcher, and validation worker are byte-identical to the independently verified run-270 package. The verifier, report, artifact, and package are preserved under `outputs/` as `verify_run271_independent.py`, `Soggfy-run271-package-evidence.json`, `Soggfy-run271-artifact.zip`, and `Soggfy-v3.0.0-rc.88-Windows-x64-run271.zip`.

Run 271 verifies CI and package provenance, not pinned-client runtime compatibility. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 270 and independent RC88 package verification

Exact PR-head commit `56641253b090e334ff9b1c102e61f58d1046fca2` passed all four jobs in [CI run 270](https://github.com/wefalltomorrow/Soggfy/actions/runs/45961174202): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/diagnostics tests, x64 release build, and package checks. GitHub artifact `15181348236` is 3,331,846 bytes with SHA-256 `d6014b59948e3771bdae3067015bdd81109b346ddd2472e2c8725ad7b6681196`; its 3,333,935-byte RC88 package has SHA-256 `a26c9399d22c3181e7545ac230a1b5a32280cab8a50fcb6dd5e6ad33ec6892ba`.

Independent verification passed outer and inner ZIP integrity and safe-path checks, all seven manifest hashes, required content, helper digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged source/text files against the exact PR head and parent. The release DLL, launcher, and validation worker are byte-identical to the independently verified run-269 package. The verifier, report, artifact, and package are preserved under `outputs/` as `verify_run270_independent.py`, `Soggfy-run270-package-evidence.json`, `Soggfy-run270-artifact.zip`, and `Soggfy-v3.0.0-rc.88-Windows-x64-run270.zip`.

Run 270 verifies CI and package provenance, not pinned-client runtime compatibility. The pinned Spotify DLL identity confirms file identity only. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending the specified ownership, provenance, freshness, completeness, replacement-preservation, and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 269 and independent RC88 package verification

Exact PR-head commit `538beb48eb78dd8b5c44a150fc4f61904d89f8f2` passed all four jobs in [CI run 269](https://github.com/wefalltomorrow/Soggfy/actions/runs/45958709502): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/diagnostics tests, x64 release build and package checks. GitHub artifact 15180013476 is 3,331,558 bytes with SHA-256 `bea0eccd360b8002fd56f4099083ab1ada72ab783f18f181718047a417fc46cf`; its 3,333,591-byte RC88 package has SHA-256 `2524d21bc063fbc35bb67f1e601f00a688b72b43b03b1ffe3eb2cfc1adf640a3`.

Independent verification passed outer and inner ZIP integrity and safe-path checks, all seven manifest hashes, required content, validation-helper digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged source/text files against the exact PR head and parent. The release DLL, launcher and validation worker are byte-identical to the independently verified run-268 package. The verifier, report, artifact and package are preserved under outputs/ as `verify_run269_independent.py`, `Soggfy-run269-package-evidence.json`, `Soggfy-run269-artifact.zip`, and `Soggfy-v3.0.0-rc.88-Windows-x64-run269.zip`. The public RC88 prerelease still carries the run-261 package; run 269 has not been attached.

Run 269 verifies CI and package provenance, not pinned-client runtime compatibility. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live Spotify installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending the required ownership, provenance, freshness, completeness, replacement-preservation and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 268 and independent RC88 package verification

The documentation-only PR-head commit 613acf21d0821efcb3234e1cdf6bf3a3bae053fb (functional parent 2b1ee347786a8729ad171e415a2165a341947efb) passed all four jobs in [CI run 268](https://github.com/wefalltomorrow/Soggfy/actions/runs/45955316436): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the Windows maintenance, diagnostics, build and package checks. GitHub artifact 15178858217 is 3,331,409 bytes with SHA-256 b2de32354e28416996c068aac8d781c95bc854c3d0376ba10ae42017dfb36a9a; its 3,333,429-byte RC88 package has SHA-256 4d9155df4882961d28748dff4f4de371b52e6f573077e853a16e6a1b1b587f87.

Independent verification passed outer and inner ZIP integrity and safe-path checks, all seven manifest hashes, required content, validation-helper digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged source/text files against the exact head and parent. The release DLL, launcher and validation worker are byte-identical to the independently verified run-267 package. The verifier, report, artifact and package are preserved under outputs/ as verify_run268_independent.py, Soggfy-run268-package-evidence.json, Soggfy-run268-artifact.zip, and Soggfy-v3.0.0-rc.88-Windows-x64-run268.zip. The public RC88 prerelease still carries the run-261 package; run 268 is not attached.

The pinned Spotify 1.3.1.234 DLL identity remains 42,852,224 bytes, SHA-256 210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f; this confirms file identity only. Runtime provider selection, callback completion and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, live Spotify installation/restart, and Classic save-dialog acceptance remain unverified. Production native MP3 capture and saved-recording metadata refresh remain disabled pending the specified ownership, provenance, freshness, completeness, replacement-preservation and lifecycle evidence. PR merge and official release remain separate gates.

## November 27 CI run 267 and independent RC88 package verification

Exact PR-head commit `2b1ee347786a8729ad171e415a2165a341947efb` passed all four
jobs in [CI run 267](https://github.com/wefalltomorrow/Soggfy/actions/runs/45952412317):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows maintenance, diagnostics, build and package checks. GitHub artifact
`15176949768` is 3,331,156 bytes with SHA-256
`a970ee2e57338f285c87c51c6166dbb047a606123f6f5043fc6d3e51ff10ec1e`; its
3,333,144-byte RC88 package has SHA-256
`b87c1f36147275d27d433d2dd91cb52feb7745040e6500089403732b00bb5d72`.

Independent verification passed both ZIP integrity and safe-path checks, all
seven manifest hashes, required content, validation-helper digest binding,
AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged
source/text files against the designated head and parent. The release DLL,
launcher and validation worker are byte-identical to the independently
verified run-266 package. The verifier, evidence report, artifact and package
are preserved under `outputs/` as `verify_run267_independent.py`,
`Soggfy-run267-package-evidence.json`, `Soggfy-run267-artifact.zip`, and
`Soggfy-v3.0.0-rc.88-Windows-x64-run267.zip`. The public RC88 prerelease still
carries the run-261 package; run 267's package has not been attached.

The installed Spotify 1.3.1.234 DLL identity remains 42,852,224 bytes, SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`. This
confirms file identity only. Runtime provider selection, callback completion and
synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled pending completeness, provenance, ownership, freshness,
replacement-preservation and lifecycle evidence. Live Spotify installation/
restart and Classic save-dialog acceptance have not been performed. PR #64
remains open and unmerged; live installation, merge and an official release
remain separate gates.

## November 27 CI run 266 and independent RC88 package verification

Exact PR-head commit 618efeb640646e0b35d98b5e30f8e6f5b0bc90cb passed all four jobs in
[CI run 266](https://github.com/wefalltomorrow/Soggfy/actions/runs/45950304335):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows maintenance, diagnostics, build and package checks. The 3,330,879-byte
GitHub artifact (ID 15177321522) has SHA-256
5ddc26d6bfb090159351b0f050829881f1d1731e26e5e987c95a9a76c14e7a59; its
3,332,888-byte RC88 package has SHA-256
08733e1331e0abef2afb29872a976c6df861ede471d27af2957c9742165a1a88.

Independent verification passed outer and inner ZIP integrity and safe-path
checks, all seven manifest hashes, required package content, validation-helper
digest binding, AMD64/PE32+ and import checks, and normalized comparisons of all
27 packaged source/text files against the designated head and parent. The
release DLL, launcher and validation worker are byte-identical to the
independently verified run-265 package. The verifier, evidence, artifact and
package are preserved under outputs/ as verify_run266_independent.py,
Soggfy-run266-package-evidence.json, Soggfy-run266-artifact.zip, and
Soggfy-v3.0.0-rc.88-Windows-x64-run266.zip. The public RC88 prerelease still
carries the run-261 package; run 266's verified package has not been attached.

The installed Spotify 1.3.1.234 DLL identity remains 42,852,224 bytes, SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f. This
confirms file identity only. Runtime provider selection, callback completion and
synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled pending completeness, provenance, ownership, freshness,
replacement-preservation and lifecycle evidence. Live Spotify installation/
restart and Classic save-dialog acceptance have not been performed. PR #64
remains open and unmerged; live installation, merge and an official release
remain separate gates.

## November 27 CI run 265 and independent RC88 package verification

Documentation-only PR-head commit `42078f390ce68e23f300a750a3dc8314520259d2`,
whose parent is `814dee9c189e3aa6d27fba8c365ff0eaa6a856d4`, passed all four jobs
in [CI run 265](https://github.com/wefalltomorrow/Soggfy/actions/runs/45947001340):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows maintenance, diagnostics, build and package checks. The 3,330,643-byte
GitHub artifact (ID 15175581779) has SHA-256
`2fa04e41ce3e7e9310a3599355aa7f0ba29876db16631b582c261ab44385a0db`; its
3,332,652-byte RC88 package has SHA-256
`3d2337f65e5f2392970b5502520e1f989d53e0f35e4116a56cc5f14206dd99ff`.

Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required package content, validation-helper digest binding,
AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged
source/text files against the designated head and parent. The release DLL,
launcher and validation worker are byte-identical to the independently verified
run-264 package. The verifier, evidence, artifact and package are preserved under
`outputs/` as `verify_run265_independent.py`,
`Soggfy-run265-package-evidence.json`, `Soggfy-run265-artifact.zip`, and
`Soggfy-v3.0.0-rc.88-Windows-x64-run265.zip`. The public RC88 prerelease still
carries the run-261 package; run 265's verified package has not been attached.

The installed Spotify 1.3.1.234 DLL identity remains 42,852,224 bytes, SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`. This
confirms file identity only. Runtime provider selection, callback completion and
synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled pending completeness, provenance, ownership, freshness,
replacement-preservation and lifecycle evidence. Live Spotify installation/
restart and Classic save-dialog acceptance have not been performed. PR #64
remains open and unmerged; live installation, merge and an official release
remain separate gates.

## November 27 CI run 264 and independent RC88 package verification

Documentation-only PR-head commit 814dee9c189e3aa6d27fba8c365ff0eaa6a856d4,
whose parent is the run-263 implementation commit
c61e2c77ec47c804339e3b1ebcfd4590763968c5, passed all four jobs in
[CI run 264](https://github.com/wefalltomorrow/Soggfy/actions/runs/45944286876):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows maintenance, diagnostics, build and package checks. The 3,330,217-byte
GitHub artifact (ID 15175111073) has SHA-256
74b03d094b214a1baaea06bde7d7d86b072764f64e94726900fcf3ac11fa49f2; its
3,332,244-byte RC88 package has SHA-256
78f952c409237a78d3f542e5f225e4a8441f77ac0d0e4db35979d9cac9411e30.

Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required package content, validation-helper digest binding,
AMD64/PE32+ and import checks, and normalized comparisons of all 27 packaged
source/text files against the designated head and parent. The release DLL,
launcher and validation worker are byte-identical to the independently verified
run-263 package. The verifier, evidence, artifact and package are preserved
under outputs/ as verify_run264_independent.py,
Soggfy-run264-package-evidence.json, Soggfy-run264-artifact.zip, and
Soggfy-v3.0.0-rc.88-Windows-x64-run264.zip. The public RC88 prerelease still
carries the run-261 package; run 264's verified package has not been attached.

The installed Spotify 1.3.1.234 DLL identity remains 42,852,224 bytes, SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f. This
confirms file identity only. Runtime provider selection, callback completion
and synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled pending completeness, provenance, ownership, freshness,
replacement-preservation and lifecycle evidence. Live Spotify
installation/restart and Classic save-dialog acceptance have not been
performed. PR #64 remains open and unmerged; live installation, merge and an
official release remain separate gates.

## November 27 CI run 263 and independent RC88 package verification

The exact PR-head commit c61e2c77ec47c804339e3b1ebcfd4590763968c5 passed all
four jobs in [CI run 263](https://github.com/wefalltomorrow/Soggfy/actions/runs/45941874459):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows maintenance, diagnostics, release-build and package checks. The
3,330,101-byte GitHub artifact (ID 15173499129) has SHA-256
fdd8123587de8f312a29f4e4f045e2ec83c0b91ba91513545ff39e593f0c5ff9; its
3,332,125-byte RC88 package has SHA-256
536151c006f83e76ba2cf8fcbaa42eb859b83bcd20c0a364e7aa9ab659211511.

Independent verification passed both ZIP integrity and safe-path checks, all
seven manifest hashes, required package contents, validation-helper digest
binding, AMD64 PE/import constraints, and normalized comparisons of all 27
packaged source/text files to the exact head and parent. The packaged DLL,
launcher and validation worker are byte-identical to the independently
verified run-262 package. The verifier, evidence, artifact, and package are
preserved under outputs/ as verify_run263_independent.py,
Soggfy-run263-package-evidence.json, Soggfy-run263-artifact.zip, and
Soggfy-v3.0.0-rc.88-Windows-x64-run263.zip. The public RC88 prerelease still
carries the run-261 package; the run-263 package has not been attached.

The installed Spotify 1.3.1.234 DLL was rechecked on November 27: 42,852,224
bytes and SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f, matching
the pinned artifact. Spotify was not running. Ghidra remains unconfigured,
Hopper is unsupported on Windows, and no IDA provider is registered, so no new
runtime evidence was obtained. Provider selection, callback completion and
synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native podcast MP3 capture and saved-recording metadata
refresh remain disabled pending provenance, completeness, ownership, freshness,
replacement-preservation, and lifecycle evidence. Live installation/restart
and Classic save-dialog acceptance have not been performed. PR #64 remains
open and unmerged; live installation, merge, and official release remain
separate gates.

## November 27 CI run 260 and independent package verification

Exact PR-head commit 5fa7ef6f3992b5afd31ba2078b1c4e6ba505beda passed all
four jobs in [CI run 260](https://github.com/wefalltomorrow/Soggfy/actions/runs/45933391718):
native tests, two seeded 20,000-iteration ASan/UBSan campaigns, and the Windows
maintenance/publication/settings/diagnostics/build/package job. GitHub artifact
15169483767 is 3,328,960 bytes with SHA-256
64b96adc7693d4b278553ad44d368551df4486332ab77f57e96c65d435edc0be. Its
3,330,969-byte RC88 package has SHA-256
5bb6969e75de81a312f4daf63112a7c6df5744b19ad040bc3fa26502025dcbc8.

Independent verification passed both ZIP integrity and safe-path checks, all
seven manifest hashes, required-content and helper-digest binding checks, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files against the exact commit. The evidence report, reproducible
verifier, downloaded artifact, and extracted package are preserved locally as
outputs/Soggfy-run260-package-evidence.json, outputs/verify_run260.py,
outputs/Soggfy-run260-artifact.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run260.zip.

The run-260 package has not yet been uploaded to the public RC88 prerelease.
This verifies CI and package contents, not live Spotify behavior. The pinned
Spotify DLL identity is confirmed, but runtime provider selection, callback
completion and synchronized teardown, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native podcast MP3 capture and saved-recording
metadata refresh remain disabled pending provenance, completeness, ownership,
freshness, replacement-preservation, and lifecycle evidence. Live Spotify
installation/restart and Classic save-dialog acceptance have not been
performed. PR #64 remains open and unmerged; live installation, merging, and
official release remain separate gates.

## November 26 CI run 258 and independent package verification

Exact PR-head commit a91ca19838dc297e4b39f6c9b02523b9f01708b6 passed all four
jobs in [CI run 258](https://github.com/wefalltomorrow/Soggfy/actions/runs/45835430295): native
regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. GitHub artifact 15125373611 is 3,328,214 bytes
with SHA-256
1909d1de037cde9313ce3678e15312c76fa9592785253c90bd349de7191c276f. Its
3,330,211-byte RC88 package has SHA-256
f72293040937af0ffe772b9ac01ad2de71c1296982d63a5c4192a83b429a8f58.

Independent verification passed both ZIP integrity checks, safe archive paths,
all seven manifest hashes, required contents, helper digest binding, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files against the exact PR-head source commit. The reproducible
verifier and report are outputs/verify_run258.py and
outputs/Soggfy-run258-package-evidence.json; the exact outer artifact and
inner package are preserved in the local outputs folder. This commit adds
verification documentation/evidence on top of the run-257 checkpoint; it does
not change functional source.

## November 26 CI run 257 and independent package verification

Exact PR-head commit `15cf607e768e3035c833dd673017db3ad9895a7e` passed all four
jobs in [CI run 257](https://github.com/wefalltomorrow/Soggfy/actions/runs/45830489733):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. GitHub artifact `15122994121` is 3,327,714 bytes
with SHA-256
`91e0721524cc73b75fe87e6dc71104f62cd202503f2b28c805c731fc7215f9a5`. Its
3,329,705-byte RC88 package has SHA-256
`61204629b6c18829e755ce5752f74d8e6c63cd1af9c6ef6ae28e0895bb6fa2fc`.

Independent verification passed both ZIP integrity checks, safe archive paths,
all seven manifest hashes, required contents, helper digest binding, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files against the exact PR-head source commit. The reproducible
verifier and report are `outputs/verify_run257.py` and
`outputs/Soggfy-run257-package-evidence.json`; the artifact and extracted
package are preserved in the local outputs folder. This commit changes only
documentation and verification evidence relative to functional source commit
`ac232c3719a971c18849257b28b2eec3426e9f97`.

The run-257 package has not been uploaded to the public RC88 prerelease. The
latest official release remains v3.0.0-rc.61. Pinned-client runtime
acceptance, live installation and restart, PR merge, and official release
remain separate gates described below.

## November 26 CI run 256 and independent package verification

Functional source commit ac232c3719a971c18849257b28b2eec3426e9f97 passed all four jobs in [CI run 256](https://github.com/wefalltomorrow/Soggfy/actions/runs/45822129144): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows maintenance/publication/settings/logging/metadata/quality tests, x64 release build, and package checks. The exact GitHub artifact 15120580115 is 3,327,152 bytes with SHA-256 85b76b2b04902cb6c48b92a20addea96436937584b3d679f5da485afa27081d. Its 3,329,128-byte RC88 package SHA-256 is 46b6e0bcc19fde1faab5a662b45fa23c1f21a57a3f18ba526f5463c8424468e3.

Independent verification passed outer and inner ZIP integrity, safe archive paths, all seven manifest hashes, required contents, helper digest binding, AMD64 PE/import checks, and normalized source matching for all 27 packaged source/text files. The documentation-only run-256 head preserved the functional source tree from the previous verified package; changed documentation members were checked against their exact commit blobs. The verifier and report are tracked as outputs/verify_run256.py and outputs/Soggfy-run256-package-evidence.json; the extracted package is preserved in the local outputs folder.

Run 255 passed CI, but its exact ZIP was not independently inspected; run 256 verification applies to its own artifact. Neither the run-254 nor run-256 package was uploaded to the public RC88 prerelease. The latest official release remains v3.0.0-rc.61. Pinned-client runtime acceptance, live installation and restart, merge, and official release remain separate gates described below.

## November 26 CI run 255 evidence checkpoint

At this checkpoint, PR-head commit `c99be2db84bbe16d7c6367588b32d8a73fa2a8e6` passed all
four jobs in [CI run 255](https://github.com/wefalltomorrow/Soggfy/actions/runs/45815884067):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. The bound GitHub artifact `15117035731` is 3,326,478
bytes with digest `4f2779c693edb079189500af1aefdd0c7f59f2aba7985611bce109613a8cef27`.
This commit only updates documentation relative to the run-254 evidence commit;
the functional source tree is unchanged. The run-255 ZIP itself has not been
independently downloaded and inspected, so its package-verification milestone
remains open even though run 254's package for the same functional source passed
independent verification below. The public RC88 prerelease has not been updated.

## November 26 CI run 254 and independent package verification

Exact PR-head commit `1e55d2085d79e1ec5ab4112de60d189e4e68eb7c` passed all
four jobs in [CI run 254](https://github.com/wefalltomorrow/Soggfy/actions/runs/45811303180):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. GitHub artifact `15114965495` is bound to that exact
commit. Its 3,326,190-byte outer ZIP SHA-256 is
`c0d3ba92876ea8afbbf46f3dd982be90b7c14533e6c64772cdcf513b0da63f2d`; the
3,328,201-byte RC88 package SHA-256 is
`141b6b034c811bb0c1de4d249408d18ab747e7b3e2329d52678cbf97dcdff7d5`.

Independent verification passed both ZIP integrity checks, safe archive paths,
all seven manifest hashes, required contents, helper digest binding, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files. The commit changed only README.md, RELEASE_NOTES.md and
MILESTONES.md from run 253's source parent; their exact Git blob identities
were checked. The verifier and report are `outputs/verify_run254.py` and
`outputs/Soggfy-run254-package-evidence.json`; the extracted package is
`outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run254.zip`.

The public RC88 prerelease still contains the run-252 package and the earlier
RC88 asset. The run-254 package has not been uploaded. This verifies CI and
package contents, not live Spotify behavior. The pinned installed Spotify DLL
identity matches the expected 42,852,224-byte artifact with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, but
runtime provider selection, callback completion and synchronized teardown,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Production native MP3
capture and saved-recording metadata refresh remain disabled pending
completeness, provenance, ownership, freshness, replacement-preservation, and
lifecycle evidence. Live Spotify installation/restart and Classic save-dialog
acceptance have not been performed. PR #64 remains open and unmerged; live
installation, merging, and official release remain separately gated.

## November 26 CI run 253 and independent package verification

Exact PR-head commit `5f435c951a5b931a6c26edabbcff61208f9056e4` passed all
four jobs in [CI run 253](https://github.com/wefalltomorrow/Soggfy/actions/runs/45799282075):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. GitHub artifact `15107083471` is bound to that exact
commit. The 3,325,847-byte outer ZIP SHA-256 is
`50d5e4dcd6e540706ba68e3249b3f4ff95b755ac2c8dfddab5703ed36d3c5194`; the
3,327,856-byte RC88 package SHA-256 is
`2c76efda1602c940cebb645620b194fea5c2fd5276f4470654328942ff5a4df6`.

Independent verification passed both ZIP integrity checks, safe archive paths,
all seven manifest hashes, required contents, helper digest binding, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files. The verifier and report are
`outputs/verify_run253.py` and `outputs/Soggfy-run253-package-evidence.json`;
the verified package is
`outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run253.zip`.

The public RC88 prerelease currently contains the run-252 package and the
earlier RC88 asset; the verified run-253 package has not yet been uploaded.
This verifies CI and package contents, not live Spotify behavior. The pinned
installed Spotify DLL identity matches the expected 42,852,224-byte artifact
with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, but
runtime provider selection, callback completion and synchronized teardown,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Production native MP3
capture and saved-recording metadata refresh remain disabled pending
completeness, provenance, ownership, freshness, replacement-preservation, and
lifecycle evidence. Live Spotify installation/restart and Classic save-dialog
acceptance have not been performed. PR #64 remains open and unmerged; live
installation, merging, and official release remain separately gated.

## November 26 CI run 252 and independent package verification

Exact PR-head commit `e7aafcc7ca9ab4faccc7ea9c3084a1d104b2b664` passed all
four jobs in [CI run 252](https://github.com/wefalltomorrow/Soggfy/actions/runs/45794576492):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication/settings/logging/metadata/quality tests, x64 release
build, and package checks. GitHub artifact `15105875844` is bound to that exact
commit. The 3,325,277-byte outer ZIP SHA-256 is
`2849a6244e556f08490574fc2f1705c1c64328bfbf15a59fe2f69dee69ccebc7`; the
3,327,264-byte RC88 package SHA-256 is
`65b4f1dd8bee391f464dd204724eb6d2e9078d29cc787b0af0b1a4af3d88a4d4`.

Independent verification passed both ZIP integrity checks, safe archive paths,
all seven manifest hashes, required contents, helper digest binding, AMD64
PE/import checks, and normalized source matching for all 27 packaged
source/text files. The verifier and report are
`outputs/verify_run252.py` and `outputs/Soggfy-run252-package-evidence.json`;
the verified package is `outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run252.zip`.
The package is attached to the existing RC88 prerelease as a distinct asset;
the earlier asset is preserved.

This verifies CI and package contents, not live Spotify behavior. The pinned
installed Spotify DLL identity matches the expected 42,852,224-byte artifact
with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, but
runtime provider selection, callback completion and synchronized teardown,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Production native MP3
capture and saved-recording metadata refresh remain disabled pending
completeness, provenance, ownership, freshness, replacement-preservation, and
lifecycle evidence. Live Spotify installation/restart and Classic save-dialog
acceptance have not been performed. PR #64 remains open and unmerged; live
installation, merging, and official release remain separately gated.

## November 26 CI run 251 and independent package verification

Exact PR-head commit `1379ffef5cdda78c0199d08467763cc352ba4074` passed all
four jobs in [CI run 251](https://github.com/wefalltomorrow/Soggfy/actions/runs/45790193655):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
media-observer and maintenance tests, publication/settings/logging/metadata/
quality tests, x64 release build, and package checks. GitHub artifact
`15103762991` is bound to that exact commit. The 3,325,045-byte outer ZIP
SHA-256 is
`24c151147e9d066fef855d58acee1b864700ee932c6cf59d394577bbdaceb809`; the
3,327,028-byte RC88 package SHA-256 is
`f9d4cae1a783e2bb9f3488c8af2492285478f1a5ca6117157ab3bbc29bcc1327`.

Independent verification passed both ZIP integrity checks, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier, report, and downloaded artifact are `outputs/verify_run251.py`,
`outputs/Soggfy-run251-package-evidence.json`, and
`outputs/Soggfy-Windows-x64-run251.zip`. These checks do not establish live
Spotify behavior; the runtime identity, capture-lifecycle, installation, and
Classic save-dialog evidence requirements below remain open. PR #64 remains
open and unmerged, and official release remains a separate gate.

## November 26 CI run 250 and independent package verification

Exact PR-head commit `ee51a622d74856080142704ef02feef7abf1e1c9` passed all four
jobs in [CI run 250](https://github.com/wefalltomorrow/Soggfy/actions/runs/45786376217):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
maintenance/publication tests, x64 release build, and package checks. GitHub
artifact `15101882073` is bound to that exact commit. The 3,324,675-byte outer
ZIP SHA-256 is
`f04be77a9feb834b54bd716061620cdf48e4efbbeb8e1411ff4cde0cdda0f595`; the
3,326,655-byte RC88 package SHA-256 is
`f4db7eb7e135760ca4e1f3ab11d230e53a351c3a15b6d6b1c69129c3952fc552`.

Independent verification passed both ZIP integrity checks, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier, report, and downloaded artifact are
`outputs/verify_run250.py`, `outputs/Soggfy-run250-package-evidence.json`, and
`outputs/Soggfy-Windows-x64-run250.zip`. RC88 is available as a GitHub
prerelease candidate at [v3.0.0-rc.88](https://github.com/wefalltomorrow/Soggfy/releases/tag/v3.0.0-rc.88);
the latest official release remains v3.0.0-rc.61.

These CI/package checks do not establish live Spotify behavior. The installed
Spotify DLL identity is confirmed, but runtime provider selection, callback
completion and synchronized teardown, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending provenance, completeness, ownership,
freshness, replacement-preservation, and lifecycle evidence. Live Spotify
installation/restart and Classic save-dialog acceptance have not been
performed. PR #64 remains open and unmerged; official release remains a
separate gate.

## November 26 CI run 249 and independent package verification

Exact PR-head commit 319f072204a89fcac8e3676739c582e87cdd81b3 passed all four
jobs in [CI run 249](https://github.com/wefalltomorrow/Soggfy/actions/runs/45782945346):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, Windows
media-observer and maintenance tests, publication/settings/logging/metadata/
quality tests, and x64 release build/package checks. GitHub artifact 15099799070
is bound to that exact commit. The 3,323,976-byte outer ZIP SHA-256 is
5538f989b5aed52b5c35693fe554a30a2575cb81bcf1caa484ff2363f11ff928; the
3,325,930-byte RC88 package SHA-256 is
7e3c4bcad410618a7f673622d25e3f1af8fcd2c626eee01c3fbdfda35ea48020.

Independent verification passed both ZIP integrity checks, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The packaged helper SHA-256 is
d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f. The
verifier, report, and downloaded artifact are
outputs/verify_run249.py, outputs/Soggfy-run249-package-evidence.json, and
outputs/Soggfy-Windows-x64-run249.zip.

These CI/package checks do not establish live Spotify behavior. The installed
Spotify DLL identity is confirmed, but runtime provider selection, callback
completion and synchronized teardown, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending provenance, completeness, ownership,
freshness, and lifecycle evidence. Live Spotify installation/restart and
Classic save-dialog acceptance have not been performed. PR #64 remains open and
unmerged; official release remains a separate gate, with v3.0.0-rc.61 the
latest official release.

## November 26 CI run 248 and independent package verification

PR-head commit `3ae577053a4ec3d326f1665194f95807556ccc17` passed all four
jobs in [CI run 248](https://github.com/wefalltomorrow/Soggfy/actions/runs/45779105462):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance, publication/settings/logging/diagnostics/
metadata/quality, release-build and package checks. Artifact `15098687755` is
bound to that exact commit. The 3,323,654-byte outer ZIP SHA-256 is
`b31fe11ca2a12885922f9d70d31f0d92bca3da284cf4a2e53a035a38d45dafad`; the
3,325,600-byte RC88 package SHA-256 is
`c0a69c95a7d56c77b4a2b5c427b67bd6b9483c4e932572192bd711d18a258b72`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier and report are `outputs/verify_run248.py` and
`outputs/Soggfy-run248-package-evidence.json`; the downloaded outer artifact is
preserved as `outputs/Soggfy-Windows-x64-run248.zip`.

These CI/package results add no live Spotify evidence. The pinned Spotify DLL
identity remains confirmed, but provider selection, callback completion and
synchronized teardown, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled pending their stated runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR #64 remains open and unmerged; official
release remains a separate gate, with v3.0.0-rc.61 the latest published build.

## November 26 CI run 247 and independent package verification

PR-head commit 599955af2ae67bf5d7d1bd2c659b67e626da3755 for run 247 passed all
four jobs in [CI run 247](https://github.com/wefalltomorrow/Soggfy/actions/runs/45771781561):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release-build and package checks. Artifact
15096210940 is bound to that exact commit. The 3,322,540-byte outer ZIP SHA-256
is facfcc12981a50b6d538c46aa3f3a267d02c4ce729bdddae2faa9a61cd6195e7; the
3,324,459-byte RC88 package SHA-256 is
a312fffd53ce12ba1f104edf0783c7d887dfa8ada87698dcf951b9a02d7b835f.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier and report are outputs/verify_run247.py and
outputs/Soggfy-run247-package-evidence.json.

On November 26, the installed Spotify.dll again matched the pinned 1.3.1.234
artifact (42,852,224 bytes; SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f); Spotify was
not running. Ghidra is unconfigured, Hopper is unsupported on this Windows host,
and no IDA provider is registered. This confirms artifact identity only. Runtime
provider selection, callback completion and synchronized teardown,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Production native MP3
capture and saved-recording metadata refresh remain disabled pending the stated
runtime provenance, ownership, freshness and lifecycle evidence. Live
installation/restart and Classic save-dialog acceptance have not been performed.
PR #64 remains open and unmerged; official release remains a separate gate.

## November 26 CI run 246 and independent package verification

Candidate documentation commit `9be27af791a124122378ded618fd98eaf107d141`
passed all four jobs in [CI run 246](https://github.com/wefalltomorrow/Soggfy/actions/runs/45768080754):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15094231457` is bound to that exact commit. The 3,322,301-byte outer ZIP
SHA-256 is
`af9818a8afa6c7ae4fb6ed2aa73107fc05121c2b9b8339475a23dffdbb02a375`; the
3,324,224-byte RC88 package SHA-256 is
`460f2c2581720cd0ec9c821ba00d9962938dccddafa9d4cfbe8d77f0a8b56118`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run246.py` and
`outputs/Soggfy-run246-package-evidence.json`.

These CI/package checks add no live Spotify evidence. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 245 and independent package verification

Candidate commit `c1e85459316ba02cf25968e6d033d168350ae11f` passed all four
jobs in [CI run 245](https://github.com/wefalltomorrow/Soggfy/actions/runs/45765325090):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15092163956` is bound to that exact commit. The 3,322,128-byte outer ZIP
SHA-256 is
`60a519c92231a4c4c2f53b9f82f314c20a9d7b72a98b16486fa198683fa198ff`; the
3,324,054-byte RC88 package SHA-256 is
`e4720ede375825682cd07f570b6840ae20a479127376f6bee093801c5bb48de6`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run245.py` and
`outputs/Soggfy-run245-package-evidence.json`.

These CI/package checks add no live Spotify evidence. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 244 and independent package verification

Candidate commit `61a5547d2fcea7e522cff04ad573c07257eb1629` passed all four
jobs in [CI run 244](https://github.com/wefalltomorrow/Soggfy/actions/runs/45762844720):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15090738944` is bound to that exact commit. The 3,321,926-byte outer ZIP
SHA-256 is
`d8d56d8f834e7b1b001028c7c2d8279a8a9d6bf135475e613e1f0c0cafdea82b`; the
3,323,879-byte RC88 package SHA-256 is
`b03bfbfdb7e7df39ac72854608fd5a4ce3cbfaa047f5c1c8549b0326463de6a3`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.

These CI/package checks add no live Spotify evidence. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 243 and independent package verification

Documentation commit `612aa8cdca2c83063eb764a42ff2c764b8c4dd85` passed all four
jobs in [CI run 243](https://github.com/wefalltomorrow/Soggfy/actions/runs/45760338468):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15089259771` is bound to that exact commit. The 3,321,775-byte outer ZIP
SHA-256 is
`89995704d5647a7a6c330f6f4d8cfb62dfa705e409df08fecadc81b807a755c`; the
3,323,730-byte RC88 package SHA-256 is
`6ad59e1392edf7b94de65b8f42711a7455ea6224bec8433917721b8ec65e00f3`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run243.py` and
`outputs/Soggfy-run243-package-evidence.json`.

These CI/package checks add no live Spotify evidence. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 242 and independent package verification

Candidate commit `cd7c2354f861db8d089d793bce91374a94e3751d` passed all four
jobs in [CI run 242](https://github.com/wefalltomorrow/Soggfy/actions/runs/45757426193):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15090025792` is bound to that exact commit. The 3,321,571-byte outer ZIP
SHA-256 is
`683f5c5b0f6c1c70452df9843243e61cab4bfbb80dae8944bb70bcf46e0a763b`; the
3,323,537-byte RC88 package SHA-256 is
`b77e33bdb75a18c4066069a1773f17453402dafc14480cae7a3eea0ba7a8d432`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run242.py` and
`outputs/Soggfy-run242-package-evidence.json`.

This validation adds no live Spotify evidence. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime provenance, ownership, freshness
and lifecycle evidence. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 241 and independent package verification

RC88 candidate commit `28e5a5c21cb47757aaae414458dfeb903d8141e4` passed all four
jobs in [CI run 241](https://github.com/wefalltomorrow/Soggfy/actions/runs/45755018722):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15088321628` is bound to that exact commit. The 3,321,409-byte outer ZIP
SHA-256 is
`100011ee88795619bf8d5386766fbceb798d6f68f52a2132cb6f6933e4bbf618`; the
3,323,368-byte RC88 package SHA-256 is
`be30527a0b78aa873dc4754a2cdf212eb2a03ada03ade1263d3a5d72b687d3f2`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run241.py` and
`outputs/Soggfy-run241-package-evidence.json`.

This documentation-only validation does not add live Spotify evidence. Provider
selection, callback completion and synchronized lifetime, decoder-to-playback
association, ad/DJ/interstitial isolation and transitions, and exact-instance
current-track skip remain unverified. Production native MP3 capture and saved-
recording metadata refresh remain disabled pending runtime provenance, ownership,
freshness and lifecycle evidence. Live installation/restart and Classic save-
dialog acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 240 and independent package verification

RC88 source commit `481278bef67c1fb314715054648702b6f53470b0` passed all four
jobs in [CI run 240](https://github.com/wefalltomorrow/Soggfy/actions/runs/45752734333):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15087197241` is bound to that exact commit. The 3,321,144-byte outer ZIP
SHA-256 is
`533b139dfbf3676aa88f6a7c38fd7a19f576da98df79c7d274dc907f9484adf3`; the
3,323,108-byte RC88 package SHA-256 is
`4861bf5d3b9ade04c6de194097044ca93d09aa848a9c4907b6997be1dafa1cce`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run240.py` and
`outputs/Soggfy-run240-package-evidence.json`.

This documentation-only validation does not add live Spotify evidence. Provider
selection, callback completion and synchronized lifetime, decoder-to-playback
association, ad/DJ/interstitial isolation and transitions, and exact-instance
current-track skip remain unverified. Production native MP3 capture and saved-
recording metadata refresh remain disabled pending runtime provenance, ownership,
freshness and lifecycle evidence. Live installation/restart and Classic save-
dialog acceptance have not been performed. PR merge and official release remain
separate gates.

## November 26 CI run 239 and independent package verification

PR #64 head commit `a7662d05eb9e890d2006d82ce1d6edc0c9604ac4` passed all four
jobs in [CI run 239](https://github.com/wefalltomorrow/Soggfy/actions/runs/45750140372):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows media-observer, maintenance transaction/watch, publication/settings/
logging/diagnostics/metadata/quality, release build and package checks. Artifact
`15086211334` is bound to that exact commit. The 3,320,838-byte outer ZIP
SHA-256 is
`0455c1a6acc637a72fcdcd3965dd6a89dd4ac94d6332c5914d892acfff7329cf`; the
3,322,796-byte RC88 package SHA-256 is
`a67d2a545ba433b80e5b2f81e65726083e5fcfb221a146ada4186190b5c39968`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The local verifier and report are `outputs/verify_run239.py` and
`outputs/Soggfy-run239-package-evidence.json`.

This run adds no live Spotify evidence. The installed Spotify DLL still matches
the pinned 1.3.1.234 artifact, but Spotify is not running and no usable native
analysis provider is available on this host. Provider selection, callback
completion and synchronized lifetime, decoder-to-playback association,
ad/DJ/interstitial isolation and transitions, and exact-instance current-track
skip remain unverified. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending their runtime provenance, ownership,
freshness and lifecycle evidence. Live installation/restart and Classic
save-dialog acceptance have not been performed. PR merge and official release
remain separate gates.

## November 26 CI run 238 and independent package verification

PR #64 head commit `7d963170728783725ee36e888f565364a67eb207` passed all four
jobs in [CI run 238](https://github.com/wefalltomorrow/Soggfy/actions/runs/45747176011):
native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and the
Windows tests/build/package checks. GitHub artifact `15085225429` is bound to
that exact commit. The 3,320,442-byte outer ZIP SHA-256 is
`58ab196311bf72ff0c33c1c62440578b249eed5b6fabb90814eac66fb5f19469`; the
3,322,399-byte RC88 package SHA-256 is
`6b1d3eb0df05cc33c4a83f970d2008471a6a81d3981924611472949b8d269448`.
Independent verification passed both ZIP integrity checks, safe paths, all seven
manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier and evidence report are `outputs/verify_run238.py` and
`outputs/Soggfy-run238-package-evidence.json`.

The installed Spotify `Spotify.dll` was rechecked at 42,852,224 bytes with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching
the pinned 1.3.1.234 artifact. Spotify is not running. The current REA session
reports Ghidra unconfigured, Hopper unsupported on Windows, and no IDA provider
registration. Thus no new native-analysis or runtime observation was obtained.
Provider selection, callback completion and synchronized lifetime,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Production native MP3
capture and saved-recording metadata refresh remain disabled pending their
runtime provenance, ownership, freshness and lifecycle evidence.

Run 238 does not perform live installation/restart or Classic save-dialog
acceptance. PR merge and official release remain separate gates. This evidence
refresh does not change the preserved UI, playback-speed target, or output paths.

## November 26 CI run 237 and independent package verification

Documentation follow-up commit `2eed5e000a271b40a851401c98a2406a6c230e40`
passed all four CI jobs in [run 237](https://github.com/wefalltomorrow/Soggfy/actions/runs/45745148727).
Artifact `15083209434` is bound to that exact commit. Its 3,320,259-byte outer
ZIP SHA-256 is
`736274387b378cde42a7baccee61e274b835d8a2f00acf83769997d15c9c9915`; the
3,322,211-byte RC88 package SHA-256 is
`be0bc452914340c684bc7e00e96ea5076fa9234f65665f75747c342014def6c5`.
Independent verification passed both ZIP integrity checks, safe paths, all seven
manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier and evidence report are in the local project outputs as
`outputs/verify_run237.py` and `outputs/Soggfy-run237-package-evidence.json`.
This documentation/evidence-only follow-up adds no new runtime compatibility
evidence; see run 234 below for the implemented scope and remaining acceptance
gates.

## November 26 CI run 236 and independent package verification

RC88 at exact PR head commit `ca8c046a2c3413cfa1a7fff8302c7633bc6bd2d5` passed
all four jobs in [CI run 236](https://github.com/wefalltomorrow/Soggfy/actions/runs/45742512762).
Artifact `15082851778` is bound to that commit. Its 3,319,898-byte outer ZIP
SHA-256 is `1a92cc961b3f4e47349244d011ee15f95a92e2f9a2d2d84bf983e2c1313c7e19`;
the 3,321,859-byte RC88 package SHA-256 is
`00a8776e6e6e3532d290c604f23190a86d794c0c25dba44c4f93213e723801ca`.
Independent verification passed both ZIP integrity checks, safe paths, all seven
manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The verifier and report are in the local project outputs as
`outputs/verify_run236.py` and `outputs/Soggfy-run236-package-evidence.json`.
This documentation/evidence-only follow-up adds no runtime compatibility
evidence; see run 234 below for the implemented and tested engineering scope
and the remaining acceptance gates.

## November 26 CI run 235 and independent package verification

RC88 at exact PR head commit `af565feca7ae5171840f423e88170fdab01dc06c` passed
all four jobs in [CI run 235](https://github.com/wefalltomorrow/Soggfy/actions/runs/45740386658).
Artifact `15081492037` is bound to that commit. Its 3,319,641-byte outer ZIP
SHA-256 is `ae205b5c58a900857584cd47db8fecb4f8f6ae7a6abe4caf7ec9826822161512`;
the 3,321,592-byte RC88 package SHA-256 is
`ebf0d83b7a705b66da422e2c00cc560467bda6f688d9c846f574923e05da5864`. The
independent verifier passed both ZIP integrity checks, safe paths, all seven
manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
See `outputs/verify_run235.py` and
`outputs/Soggfy-run235-package-evidence.json`. This documentation/evidence-only
commit adds no new runtime compatibility evidence; see the run-234 record below.

## November 26 CI run 234, package verification and native-provider recheck

RC88 at exact source commit `684758e6f173f2b20527d3cee0082fc50ce7fbb4` passed
all four jobs in [CI run 234](https://github.com/wefalltomorrow/Soggfy/actions/runs/45736957010):
native regressions; both seeded 20,000-iteration ASan/UBSan campaigns; Windows
media-observer and maintenance transaction/watch tests; Windows publication,
settings, logging, metadata and quality tests; and the x64 release build/package
checks. Artifact `15079619167` is bound to that commit. The 3,319,001-byte outer
ZIP SHA-256 is `06365337f29d8229d43bd1116535b6816a44a72133a41d67ed0d7bb2b699c792`;
the 3,320,975-byte RC88 package SHA-256 is
`48ebdc94c6531603617572d3d0e7f845a8b19da650f63b75869b0d5f3915a60d`.
Independent verification passed both ZIP integrity checks, safe paths, all
seven manifest hashes, required contents, validation-helper digest binding,
AMD64 PE/import checks, and normalized source matching for all 27 packaged
source/text files. The verifier and report are `outputs/verify_run234.py` and
`outputs/Soggfy-run234-package-evidence.json`.

On November 26 the installed Spotify 1.3.1.234 DLL was measured at 42,852,224
bytes with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching
the pinned artifact. This confirms file identity only. Spotify was not running.
The current REA session has no active binary target; Ghidra is unconfigured,
Hopper is unsupported on Windows, and no IDA adapter is configured. No client
code was executed. Provider selection, callback completion and synchronized
lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and
transitions, and exact-instance current-track skip remain unverified.

Maintenance transactions, bounded watch scans, playlist-save acknowledgements,
diagnostics, sanitizer campaigns, and package verification are implemented and
CI-covered. The Classic M3U 10,000-track guard remains covered by its 200,000-item
single-page regression. Production native MP3 capture and saved-recording
metadata refresh remain disabled pending runtime ownership, provenance,
freshness and lifecycle evidence. Live installation/restart and Classic
save-dialog acceptance have not been performed. PR #64 merge and official
release remain separate gates.

## November 26 CI run 233 and independent package verification

RC88 at exact source commit `d393ff540e39d451713226e1ca87f820b4f64025` passed
all four jobs in [CI run 233](https://github.com/wefalltomorrow/Soggfy/actions/runs/45734307041):
native regressions; both 20,000-iteration seeded ASan/UBSan campaigns; the
Windows media-observer, maintenance transaction/watch, publication, settings,
logging, metadata and quality suites; and the x64 release build/package checks.
GitHub artifact `15079286443` is bound to that commit. Its 3,318,456-byte outer
ZIP has SHA-256
`0559ce70a2f0ba60fd63f055f53f07d6677cdf9370a3ba655899fad884790cb0`; the
3,320,425-byte RC88 package has SHA-256
`1cf6d99cfd55b611ca4efb56991cd185ba9bd0acec36bb13a0b736d5d383f750`.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
checks, and normalized source matching for all 27 packaged source/text files.
The helper SHA-256 remains
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run233.py` and
`outputs/Soggfy-run233-package-evidence.json`.

The Classic M3U exporter now checks the cumulative 10,000-track limit before
appending each API page. Its regression rejects a single 200,000-item page
without sending a save request. This preserves the existing Classic interface,
paths and playback-speed behavior.

The installed Spotify DLL was rechecked against the pinned 1.3.1.234 artifact
identity as detailed below. This proves which artifact is installed, not that
runtime providers, callback completion/lifetime, decoder association,
ad/DJ/interstitial transitions or exact-instance skip are compatible. No usable
native analysis provider was available and no Spotify process was running.
Production native MP3 capture and saved-recording metadata refresh remain
disabled. Live installation/restart and Classic save-dialog acceptance have
not been performed; PR #64 merge and official release remain separate gates.

## November 26 CI run 231 and independent package verification

RC88 at exact source commit `978b1d9195360e767b39097a7d65ae6ccacd12e8` passed
all four jobs in [CI run 231](https://github.com/wefalltomorrow/Soggfy/actions/runs/45729218270):
native regression tests; both 20,000-iteration seeded ASan/UBSan campaigns;
Windows media-observer, maintenance, publication, settings, logging, metadata
and quality tests; and x64 release build/package checks. GitHub artifact
`15076671809` is bound to that commit. Its 3,318,096-byte outer ZIP has SHA-256
`6ac306da54af3c1f368642250e40b0999c93ed95017fcd4e5750f6bf74630427`; the
3,320,059-byte RC88 package has SHA-256
`b379145d4060ed8d225814be9c5cc27c6f98ffa25231de3efdca07e262f09652`.
Independent verification passed ZIP integrity and safe paths, all seven manifest
hashes, required content, helper digest binding, AMD64 PE/import checks, and
normalized comparison of all 27 packaged source/text files to the exact commit.
The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run231.py` and
`outputs/Soggfy-run231-package-evidence.json`.

Run 231 is a documentation/evidence refresh of the same RC88 implementation
already covered by run 230. It adds no new Spotify runtime evidence. The pinned
Spotify 1.3.1.234 artifact identity was rechecked November 26 as recorded below,
but no Spotify code was executed. Runtime provider selection, callback completion
and synchronized lifetime, decoder-to-playback association, ad/DJ/interstitial
isolation and transitions, and exact-instance current-track skip remain
unverified. Production native MP3 capture and saved-recording metadata refresh
remain disabled. Live installation/restart and Classic save-dialog acceptance
have not been performed. PR #64 merge and official release remain separate gates.

## November 26 CI run 230, package verification and pinned-client recheck

RC88 at exact source commit `58048d1a1f4bae28e9944a51ef0cf48656500f2b` passed
all four jobs in [CI run 230](https://github.com/wefalltomorrow/Soggfy/actions/runs/45622191137):
native regression tests; both 20,000-iteration seeded ASan/UBSan campaigns;
Windows media-observer, maintenance, publication, settings, logging, metadata
and quality tests; and x64 release build/package checks. GitHub artifact
`15027613274` is bound to that commit. Its 3,316,951-byte outer ZIP has SHA-256
`4c866cc3c5b4571781f84332d07448979185235803de7ec3af13b23737c2ca58`; the
3,318,951-byte RC88 package has SHA-256
`fde62d69de099d4f0182079f99d802f9e36153ed9ac136a4ceeac93479ad1040`.
Independent verification passed both ZIP integrity checks and safe paths, all
seven manifest hashes, required contents, helper digest binding, AMD64 PE/import
constraints, and normalized source matching for all 27 packaged text/source
files. The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run230.py` and
`outputs/Soggfy-run230-package-evidence.json`.

On November 26 the installed Spotify executable reported version 1.3.1.234;
`Spotify.dll` remained 42,852,224 bytes with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching
the pinned artifact. No Spotify process was running. The REA session had no
target open; Ghidra was not configured, Hopper is unsupported on this Windows
host, and IDA was not configured. No fresh native analysis or Spotify runtime
observation was possible. Static identity/dispatch probes therefore still do
not prove runtime provider selection, callback completion and synchronized
lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and
transitions, or exact-instance current-track skip. Production native MP3
capture and saved-recording metadata refresh remain disabled.

The documented implementation milestones after RC74—maintenance transactions,
bounded watch scans, playlist-save acknowledgements, diagnostics, sanitizer
campaigns and package verification—are implemented and covered by CI. Floggfy
was rechecked: v1.4.1 remains the newest listed release and both `main` and the
tag resolve to `15e1e286ea1ac474be4aff30e6db1541ba790340`. Its remaining catalog,
network-control and decoder features are product or pinned-client compatibility
work, not safe unreviewed ports. Live installation/restart and Classic save-dialog
acceptance have not been performed. PR #64 merge and official release remain
separate gates.

## November 25 CI run 229 and independent package verification

RC88 at exact source commit `af3cf2a1a978195ad96511e3c4f05fe01be3d6e8` passed
all four jobs in [CI run 229](https://github.com/wefalltomorrow/Soggfy/actions/runs/45617009227):
native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns,
Windows media-observer and maintenance tests, the Windows
publication/settings/logging/metadata/quality suite, and x64 release
build/package checks. GitHub artifact `15023503003` is bound to that commit.
Its 3,316,481-byte outer ZIP has SHA-256
`5bf513a8753024dc4f106d8f077d0baa4815eed3f7dab22c93f6b91fed35e4b2`; the
3,318,483-byte RC88 package has SHA-256
`e6b269d42879870268d471131cf052405c2ebaa2ca11ed82e2c23569c76bad64`.
Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required content, helper digest binding, AMD64 PE/import
constraints, and normalized comparison of all 27 packaged source/text files to
the tested commit. The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run229.py` and
`outputs/Soggfy-run229-package-evidence.json`.

On November 25 the installed Spotify DLL was rechecked at 42,852,224 bytes
with SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching
the pinned 1.3.1.234 artifact; no Spotify process was running. Hash-pinned
static probes checked 1,299 identity-path instructions, 81 dispatch/context
instructions and 35 scheduler-boundary instructions. They strengthen static
provenance only: the configured native analysis provider is unavailable
(`GHIDRA_INSTALL_DIR` is not set), no Spotify code was executed, and runtime
provider selection, callback completion and synchronized lifetime,
decoder-to-playback association, ad/DJ/interstitial isolation and transitions,
and exact-instance current-track skip remain unverified. Native MP3 capture
and saved-recording metadata refresh remain disabled.

Maintenance transactions, bounded watch scans, native playlist-save
acknowledgements, diagnostics, sanitizer campaigns and package verification
are implemented and CI-covered. The current Floggfy v1.4.1 comparison remains
in `FLOGGFY_20261125_REVIEW.md`; its remaining product candidates require
separate design or pinned-client evidence before they can be ported safely.
Live installation/restart and Classic save-dialog acceptance have not been
performed. PR #64 merge and official release remain separate gates.

## November 25 CI run 228, independent package verification and pinned identity follow-up

RC88 at exact source commit `a168e02dc93b65995a095fdd0a45cf5e12d92ada` passed all four jobs in [CI run 228](https://github.com/wefalltomorrow/Soggfy/actions/runs/45611267118): native regression tests, both seeded 20,000-iteration ASan/UBSan campaigns, Windows media-observer and maintenance tests, the Windows publication/settings/logging/metadata/quality suite, and x64 release build/package checks. GitHub artifact `15022175087` is bound to that commit. Its 3,316,214-byte outer ZIP has SHA-256 `a9a324edbc184258d4413be5b71288f971c2364fa2991b1490e5edd26c2d5a62`; the 3,318,220-byte RC88 package has SHA-256 `79f84dfabecefcdce0e2e64c596486711ccb90ceb0b6aca353a6757ce74b9c64`. Independent verification passed ZIP integrity and safe-path checks, all seven manifest hashes, required content, helper digest binding, AMD64 PE/import constraints, and normalized comparison of all 27 packaged source/text files to the tested commit. The helper SHA-256 is `d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The reproducible verifier and report are `outputs/verify_run228.py` and `outputs/Soggfy-run228-package-evidence.json`.

On November 25 the installed Spotify DLL was rechecked at 42,852,224 bytes with SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching the pinned 1.3.1.234 artifact. Follow-up hash-pinned static probes checked 1,299 parent-path instructions, 81 dispatch/context instructions and 35 scheduler-boundary instructions. They strengthen static provenance only: no Spotify code was executed, and no usable Ghidra or IDA provider was configured. Runtime provider selection, callback completion and synchronized lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, and exact-instance current-track skip remain unverified. Native MP3 capture and saved-recording metadata refresh remain disabled.

The v1.4.1 Floggfy source/release comparison and port decisions are recorded in `FLOGGFY_20261125_REVIEW.md`. Maintenance transactions, manual watch scanning, playlist-save acknowledgements, diagnostics, sanitizer campaigns and package verification are covered by the Windows/native CI suites. Live installation/restart and Classic save-dialog acceptance have not been performed. PR #64 merge and official release remain separate gates.

## November 25 CI run 227, package verification and pinned-client identity

PR #64 head commit `077e378fb8e06775058ebb2e73ae58491a538145` passed all four
jobs in [CI run 227](https://github.com/wefalltomorrow/Soggfy/actions/runs/45607711580):
native regressions, both seeded ASan/UBSan campaigns, Windows media-observer
and maintenance tests, the Windows publication/settings/logging/metadata/quality
suite, and x64 release build/package checks. GitHub artifact `15019757527` is
bound to that exact commit. Its 3,315,844-byte outer ZIP has SHA-256
`8e20fd89ef6581e3e7401eba5a6a2d91fc7b39d6eb02ecb9bcc2107deb2f47b5`; the
3,317,864-byte RC88 package has SHA-256
`49c5db2cf563bf9ba4970187dfab5eede08c9a7d90b4e314f4ef2286d8f4a9bc`.
Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required content, helper digest binding, AMD64 PE/import
checks, and normalized comparison of all 27 packaged source/text files to the
tested commit. The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run227.py` and
`outputs/Soggfy-run227-package-evidence.json`. The verifier was rerun locally
and passed.

The installed Spotify executable reports version 1.3.1.234. Its 42,852,224-byte
`Spotify.dll` has SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching
the pinned runtime artifact. No Spotify process was running during this check.
The available deep-analysis providers are not configured on this workstation
(Ghidra and IDA); this check confirms file identity only, not runtime behavior.
Provider selection, callback completion and synchronized lifetime, decoder-to-
playback association, ad/DJ/interstitial isolation and transitions, exact-
instance current-track skip, and production MP3 capture remain unverified.
Production native MP3 capture and saved-recording metadata refresh remain
disabled. Live installation/restart and Classic save-dialog acceptance, PR #64
merge, and official release remain separate gates.

## November 25 CI run 226 and independent package verification

Documentation/source commit `50c36577b94627030717cd872ed74ae13059bf7d`
passed all four jobs in [CI run 226](https://github.com/wefalltomorrow/Soggfy/actions/runs/45604564058): native regressions, both seeded 20,000-iteration ASan/UBSan
campaigns, Windows media-observer and maintenance tests, the Windows
publication/settings/logging/metadata/quality suite, and the x64 release
build/package checks.

GitHub artifact `15017619031` is bound to that exact commit. Its 3,315,454-byte
outer ZIP has SHA-256
`8fa3feb7dc01c80b19a825e9efb06ee8430b579abf4d50ccd8d660bc9a657e69`; the
3,317,496-byte RC88 package has SHA-256
`b391019e22c5dfaab06a8a6f66ae99d672bf225faa69cfe78bda4fc0b626b55b`.
Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required package content, the DLL-bound validation-helper
digest, AMD64 PE/import checks, and normalized comparison of all 27 packaged
source/text files with the tested commit. The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run226.py` and
`outputs/Soggfy-run226-package-evidence.json`.

A follow-up static recheck again matched the pinned Spotify DLL
(42,852,224 bytes; SHA-256
`210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`) and
passed 1,299 identity-path, 81 dispatch/import, and 35 scheduler-boundary
instruction checks using Capstone. The reports are the three
`outputs/*20261125-followup1.json` files. This confirms the inspected static
paths only: no Spotify execution or usable Ghidra/REA provider evidence was
available. Runtime provider selection, callback completion and synchronized
lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and
transitions, exact-instance current-track skip, and production MP3 capture
remain unverified. Production native MP3 capture and saved-recording metadata
refresh remain disabled. Live install/restart and Classic save-dialog
acceptance, PR #64 merge and official release remain separate gates.

## November 25 CI run 225 and playback-identity recovery fence

PR #64 source commit `054137c036dbe6ffd0aa593b6ec316721db16955` adds
playback-ID fencing to Classic recovery retries and skip decisions so work
from an earlier playback cannot act on a later track. All four jobs passed in
[CI run 225](https://github.com/wefalltomorrow/Soggfy/actions/runs/45600564087):
native regression tests, both seeded ASan/UBSan campaigns, Windows
media-observer and maintenance tests, the Windows publication/settings/logging/
metadata/quality suite, and release build/package checks.

GitHub artifact `15017535237` is bound to that exact commit. Its 3,315,013-byte
outer ZIP has SHA-256
`6bd40f9a5ac7e02887ddc3c9d38d75ef99c18c4f0916b154a730dac51a24053d`; the
3,316,980-byte RC88 package has SHA-256
`9f6a799833f74301e4ba0265975ff1aab803a679d3460ffe0b84328e69880f44`.
Independent verification passed ZIP integrity and safe-path checks, all seven
manifest hashes, required package content, the DLL-bound validation-helper
digest, AMD64 PE/import checks, and normalized comparison of all 27 packaged
source/text files with the tested commit. The helper SHA-256 is
`d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The
reproducible verifier and report are `outputs/verify_run225.py` and
`outputs/Soggfy-run225-package-evidence.json`.

These checks establish CI and package provenance, not live Spotify behavior.
Pinned runtime/provider selection, callback completion and synchronized
lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and
transitions, exact-instance current-track skip, production MP3 capture, and
Classic save-dialog acceptance still need the stated live evidence. Production
native MP3 capture and saved-recording metadata refresh remain disabled. No live
installation/restart was performed; PR #64 merge and official release remain
separate gates.

## November 25 CI run 223 and independent package verification

RC88 passed all four CI jobs in [run 223](https://github.com/wefalltomorrow/Soggfy/actions/runs/45591471028) for exact source commit `2d1d757c13a669195ff4470db8b7371d0853294f`: native regression tests, both 20,000-iteration seeded ASan/UBSan campaigns, Windows media-observer and maintenance transactions, the Windows publication/settings/logging/metadata/quality suite, and the release build/package checks. GitHub artifact `15012825498` is bound to that commit. Its 3,313,310-byte outer ZIP has SHA-256 `e4cfbb0cbe52277e18f95278874066a278abea1f136ad5b78875e44b011f647b`; the 3,315,388-byte RC88 package has SHA-256 `a8d1c9b1f668c9d2c15790ed3f8b37ccec872562d11c0c8cec20db30e11a0ca8`. Independent verification passed ZIP integrity and safe-path checks, all seven manifest hashes, required contents, helper digest binding, AMD64 PE/import constraints, and normalized comparison of all 27 packaged source/text files to the tested commit. The helper SHA-256 is `d0e60dd3662ee57d585cb961f66b1617608e8f50b6cd11a120bc0831f190bd1f`. The reproducible verifier and report are `outputs/verify_run223.py` and `outputs/Soggfy-run223-package-evidence.json`.

Run 223 verifies CI and package integrity only. Pinned Spotify runtime selection, callback completion and synchronized lifetime, decoder-to-playback association, ad/DJ/interstitial isolation and transitions, exact-instance current-track skip, and production native MP3 capture still lack live evidence. Production MP3 capture and saved-recording metadata refresh remain disabled pending correctness, provenance, ownership, and lifetime evidence. Live installation/restart and Classic save-dialog acceptance, PR #64 merge, and official release remain separate gates.

## November 25 CI run 222 and pinned-client static recheck

RC88 passed all four jobs in [CI run 222](https://github.com/wefalltomorrow/Soggfy/actions/runs/45586601342) for exact source commit `ee7950113db8196071dce9c3d2cda78a96286f52`: native regressions, both 20,000-iteration seeded ASan/UBSan campaigns, Windows maintenance/integration and native suites, and release build/package checks. GitHub artifact `15010675443` is bound to that commit. The independently verified 3,312,703-byte outer ZIP has SHA-256 `83a5272ba3085d536938ace3f5ab4a199b6a2542a38eb5f5c68ad1e9b2232bc0`; its 3,314,751-byte RC88 package has SHA-256 `18e09f6f873fdb0366c0cca7c15e8c66872742870c684542b06691ac9c7be5e8`. ZIP integrity and safe paths, all seven manifest hashes, required files, helper digest binding, AMD64 PE/import constraints, and normalized comparison of all 27 packaged source/text files passed. The reproducible verifier and report are outputs/verify_run222.py and outputs/Soggfy-run222-package-evidence.json.

On November 25, the installed Spotify.dll was rechecked at 42,852,224 bytes and SHA-256 `210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f`, matching the pinned artifact; no Spotify process was running. Fresh hash-pinned static probes passed 1,299 identity-path instruction checks, 81 dispatch/import checks, and 35 scheduler-boundary checks using Capstone 5.0.7. Their reports are outputs/Soggfy-native-identity-parent-20261125.json, outputs/Soggfy-native-identity-dispatch-context-20261125.json, and outputs/Soggfy-native-notification-scheduler-boundary-20261125.json.

This confirms artifact identity and the inspected static paths only. No usable native analysis provider was configured. Runtime provider selection, callback completion and synchronized lifetime, decoder-to-playback association, ad/DJ/interstitial isolation, transitions, exact-instance current-track skip and production native MP3 capture remain unverified. Saved-recording metadata refresh remains disabled. Live installation/restart and Classic save-dialog acceptance, PR #64 merge and official release are separate gates.

## November 25 Floggfy review and native reliability fix

Prepared as v3.0.0-rc.88 for PR #64; the published release remains v3.0.0-rc.61.
The candidate is not live-accepted or officially released.

The Floggfy v1.4.1 source and release comparison is recorded in
FLOGGFY_20261125_REVIEW.md. Failed-write cleanup now marks the original open
file handle for deletion, with a Windows regression proving that a replacement
created at the old path is preserved. The complete test-native-windows.sh
suite passed locally with MinGW x64 GCC 16.2.0/MSVCRT, including the strict
kernel32.dll/msvcrt.dll helper-import policy. The import verifier now reads
both GNU and LLVM objdump PE metadata while keeping that allowlist unchanged.
An isolated full release build and ZIP verification passed, including PE/import
checks, deterministic packaging, and archive-manifest validation. The packaged
helper was byte-identical to the tested helper. All four jobs passed in [CI run
221](https://github.com/wefalltomorrow/Soggfy/actions/runs/45582817885) for exact
source commit `295488f687bf44f86c0be12c863ea6f2a33e37af`: native regressions, both
20,000-iteration seeded ASan/UBSan campaigns, Windows maintenance/integration
and native suites, release build, and package checks. GitHub artifact
`15008318103` is bound to that commit. Its 3,312,173-byte outer ZIP has SHA-256
`0d7a200b369265081e350bc488cf4311453c72f7b1c998bc70b51a2cae310c6d`; the
3,314,216-byte RC88 package has SHA-256
`0a5a69bb7228fd3adbca2a09a7547562a46009933dfa85280869a60f333f68db`.
Independent verification passed ZIP integrity and path checks, all seven
manifest hashes, required content, helper digest binding, AMD64 PE/import
checks, and normalized source comparison for all 27 packaged text/source
files. The verifier and result are `outputs/verify_run221.py` and
`outputs/Soggfy-run221-package-evidence.json`. Pinned Spotify live acceptance
remains outstanding; this candidate is not an official release.

## November 20 CI run 219 and independent package verification

Source commit `06482452065cc0f85e269737a5a5e4500efe8172` passed all four
CI jobs in run 219 (`44734949744`): native regressions, both 20,000-iteration
seeded ASan/UBSan campaigns, and Windows maintenance/integration/release
packaging. GitHub artifact `14629411727` is bound to that source commit. Its
3,310,454-byte outer archive matches GitHub SHA-256
`75ddf3be99647910c74eb2b4fefedf6ac3c780b8a7af483cf0c8b3218e2864f4`. The
3,312,377-byte RC87 package has SHA-256
`3a35c8f101948248a51831cf77a61a6a42c2949bbd288246b73412308de88a93`.
Independent checks passed ZIP CRC and path safety, all seven manifest hashes,
required files, validation-helper digest binding, AMD64 PE/import checks, and
normalized exact-source comparison for all 27 packaged text/source files. The
reproducible verifier and report are in `outputs/verify_run219.py` and
`outputs/Soggfy-run219-package-evidence.json`. This verifies CI/package
provenance; it does not close the pinned-client runtime or live-acceptance gates
below.

## November 20 CI run 218 and independent package verification

Source commit b93d88d97c835a6c80f4b53b59aeb02a757be710 passed all four
CI jobs in run 218 (44728484638): native tests, both 20,000-iteration
seeded ASan/UBSan campaigns, and Windows release packaging. GitHub artifact
14628095070 is bound to that source. Independent verification passed
outer/inner ZIP integrity, all seven package-manifest hashes, safe archive
paths and required files, validation-helper digest binding, AMD64 PE/import
checks, and normalized exact-source comparison for all 27 packaged text/source
files. The outer artifact is 3,310,185 bytes, SHA-256
92a50db942c5b2c49de8c6d0f8e87dc45bbbc0d9e168631654de994b0d9b282e;
the RC87 package is 3,312,111 bytes, SHA-256
3afbbe07437043c6da6d95d09b4c4f24e3da15aa685a1e7ca1f6b255d0fa5d86.
The reproducible verifier and report are in
outputs/verify_run218.py and outputs/Soggfy-run218-mp3-evidence.json.

This run includes bounded Layer III pair/count1 Huffman syntax traversal,
linbits/sign handling, per-granule budgets and switched-block region selection.
It does not reconstruct spectral coefficients or establish recording
completeness, provenance, native lifetime or production capture readiness.
Production MP3 capture remains disabled. At that checkpoint PR #64 was open
and unmerged; live-client acceptance and official release remain separate
gates.

## November 20 notification scheduler boundary

Added a hash-pinned static probe for the notification scheduler handoff. Its
35 checked instruction locations and a bounded .text call scan confirm that
the sole factory caller obtains a 32-byte value through a provider's virtual
+8 slot and passes it as context through 0x82d7fc and 0x82bac0 into
streaming-object +8. Task initialization/submission/cleanup dispatch through slots
+0x60/+0x68/+0x70. Cleanup passes a zero flag before destroying the task-side
object. The concrete runtime scheduler and the meaning of its cleanup call
remain unresolved; queued-work cancellation does not prove running-callback
drain. Probe evidence: outputs/Soggfy-native-notification-scheduler-boundary-20261120.json.

The pinned DLL is read statically and is not executed. At the CI 218 checkpoint,
PR #64 was open and unmerged; live-client acceptance and release remain
separate gates.

## November 20 native identity lazy-initialization path

Extended the hash-pinned callback probe to verify both KERNEL32.dll InitOnce
imports and their IAT call sites, the callback helper's +0x70 state argument,
the initializer's sole direct caller, the writer's sole direct caller, the
constructor's zeroing of +0x70/+0x78/+0x80, and the writer's unconditional +0x78
and conditional +0x80 stores. All 81 checked instruction locations and the
direct-reference/import checks pass against the pinned Spotify DLL. This
establishes a static lazy-initialization path before the selected-field read;
it does not establish runtime factory selection, value semantics, identity
correctness, full lifetime, or synchronization of later reads/replacement.
Evidence: outputs/Soggfy-native-identity-dispatch-context-20261120.json.
Live-client acceptance, PR #64 merge, and release remain separate outstanding
gates.

## November 20 native identity callback dispatch correction

The pinned callback-context follow-up corrected a provisional RVA mix-up:
factory 0x8527c0 points to an object vtable at 0x19eede0, while the
_player.proto.PlayedItems descriptor is separately located at 0x1a1ede0.
The vtable's slot +8 resolves to 0x852c34, which selects one of two inner
members and fills the callback's 32-byte output buffer. The dispatch-only check
validated 57 instruction locations and the sole direct factory caller; the
lazy-initialization follow-up below extends the same probe to 81 checks. This
clarifies static dispatch only; the data's semantic identity, live selection,
lifetime and post-initialization synchronization remain unverified. See
NATIVE_IDENTITY_AUDIT.md and
outputs/Soggfy-native-identity-dispatch-context-20261120.json.

## November 20 busy-publication retry verification

Commit `b53a2e414397f0814afbe909c6abd012acb880c2` distinguishes a busy destination from
permanent publication failure. It retains the complete capture for up to three
retries (2, 10 and 30 seconds), subject to a two-job / 512 MiB bound, and cancels
retained work when the settings generation or capture epoch changes. This keeps
retry ownership explicit while preserving the existing destination policy.

CI run 216 (`44678355380`) passed all four jobs for that exact source commit. GitHub
bound artifact `14603764378` to the commit. Independent verification passed ZIP
integrity, all seven package-manifest hashes, required-content and helper-binding
checks, AMD64 PE header/import checks, and a normalized comparison of 27 packaged
text/source files with HEAD. The outer artifact is 3,304,734 bytes, SHA-256
`94a2be817c54290ea5a91b566014ef82afbeb0274584570d5b12e86124f403ad`; the inner RC87
package is 3,306,710 bytes, SHA-256
`333713a8321410b21d10be15e2ac00da7949a511917af324ba6a40a001e773b6`. Evidence and the
reproducible verifier are in `outputs/Soggfy-run216-retry-evidence.json` and
`outputs/verify_run216.py`. This confirms CI and package provenance, not live-client
acceptance; PR #64 remains open and unmerged.

## November 20 CI artifact verification

CI run 214 (`44673329029`) passed all four jobs for source commit
`d8fde9ad98322246b118481fd6b354ee80393240`. GitHub binds artifact
`Soggfy-Windows-x64` (`14601322917`) to that exact commit. The independently
downloaded artifact is 3,290,783 bytes and matches GitHub's SHA-256
`32e55fa37b83e1ca1d016e1d5f3e1fa7a62c05d6f474c26012e916e9a7468a37`. Its
RC87 release package passes ZIP integrity checks; all seven entries in
`SHA256SUMS.txt` match. The inner package SHA-256 is
`d957b6513eb6dc79fc693d9d02eed11bb7ac024cd287e37942677d26213e12a8`.
`BUILDINFO.txt` identifies Soggfy 3.0.0-rc.87 and the x86_64 MinGW target.
This verifies CI packaging and artifact provenance, not pinned-client acceptance.

The November 20 upstream recheck found no Floggfy release or main-branch commit
newer than v1.4-RC2 (November 15) and commit
`1e0201492afc72702337fa4980dda9314b9ab000` (November 14). No additional upstream
port was identified.

November 19 upstream review: FLOGGFY_20261119_REVIEW.md pins stable v1.3 and
prerelease v1.4-RC2, records gaps and updates implementation order. Busy-file
retention/retries, unmatched recordings and expanded telemetry are not implied
complete by earlier selective ports. Bounded stream evidence and replay are now
implemented and passed full CI/package verification in run 214, as recorded above.
It also records a canceled-conversion/DONE status defect, corrected in source
with an explicit canceled result. Local object compilation and Classic status
regressions pass; full CI/package verification passed in CI run 206 as recorded
below.

## November 19 bounded stream evidence and replay

The current PR diff adds opt-in Ogg-page and FLAC compressed-read evidence,
unique per-process session folders, 48 MiB payload and 16 MiB index caps
(64 MiB combined), explicit queue-loss and incomplete markers, and a replay
validator that checks the JSONL schema, offsets, CRCs, file bounds and
completion before reconstructing streams. Partial reconstruction requires
`--allow-incomplete`. `StreamDump=0` remains the default; see AUDIO-HISTORY.md
and FLOGGFY_20261119_REVIEW.md.

Local verification passed for the replay corpus, concurrent bounded queue,
Windows logger lane and history tests, and audio_history.cpp object compilation
with Zig 0.13 targeting x86_64 Windows GNU. The object compile suppresses Zig/Clang's
-Wmissing-field-initializers diagnostic for pre-existing Publication
aggregate returns; other -Wall -Wextra -Werror checks remain enabled. Full
CI/package verification passed in run 214; pinned-client live evidence remains
pending.

## November 19 cancellation and compiler compatibility checkpoint

Source `fed216eb6f04db77590cbf7a1fd74bea5be4f1f3` passed all four jobs in
CI run 206 (`44504382147`), including both deterministic sanitizer seeds and
Windows integration/build checks. The first attempt timed out downloading
Ubuntu dependencies for one sanitizer job; rerunning the affected jobs passed.
Earlier runs 203-205 exposed GCC 15 diagnostics in test fixtures: the ID3
mutation now uses bounds-checked access, and hook/playback-speed discovery
fixtures use fixed storage for their optional duplicate entries. Strict
warnings remain enabled, and both duplicate-target ambiguity tests remain.

Independent MinGW package verification passed against merge commit
`0b644df75ff701f935c4d7fe9375adadf5a5ca0a`; its tree equals the source tree
`0c39a1c6f3b2f6b9641e6f6588c409013ce98c96`. The preserved RC87 package is
separate from earlier RC87 artifacts. Package SHA-256:
`c1cd57e43fe50474b9f11674f08d5c0dbef410ab2d588f72469232baac1f6bfe`.
Artifact SHA-256:
`1de3ab05b24ab739b935b7b6a56968a42a50178b386e35e8b6ea20ad196676b5`.
ZIP integrity, manifest, source scripts/docs/configuration, embedded Classic
scripts, AMD64 PE imports, codec licenses and DLL-bound validation helper
were checked independently. This is not a live cancellation-race test or
completion of the open milestones. The staged RC86 live-acceptance package
has not been replaced or installed.

Updated November 8, 2026. RC86 passed all four jobs in CI 42475271762 and
independent artifact verification at source 2d5e9f0cc9f90d47acdb7f7f1a8ff618324535ca.
It is a checkpoint, not completion of all work. RC87 adds supervised artwork
validation to the packaged helper. All four jobs passed in CI 42485859840 at
source 4376d13fbf893b1fb252101e047195570592cd3c, and independent MinGW package
verification passed. Live acceptance remains separate.

| Milestone | State | Completion evidence still required |
| --- | --- | --- |
| RC63-74 selective reliability work | CI/package checkpoints complete | Pinned-client acceptance remains separate |
| Converter error reporting | RC86 CI/package verified | Native and both PowerShell versions reject zero-exit stderr errors and pipe-filling diagnostics in encoding/validation. A real damaged MP3 is rejected even when its wrapper masks the decoder exit status. All four CI jobs and independent MinGW package verification passed; live acceptance remains |
| Installation-directory transaction | RC75 CI/package verified | Live installation acceptance |
| Manual watch scan cost | RC75 CI/package verified | Live acceptance |
| Native playlist save result | RC75 CI/package verified | Live save dialog |
| Native playback/decoder identity | Static candidate traced through consumer, configured generator, recovery invocation and teardown | Null fallback places the upstream read outside its allocation; a traced non-null path spans separate byte fields and part of an ownership pointer. A separate candidate has playback-ID consumer, hex-encoding and configured 16-byte generator evidence. Audio-driver recovery has a conditional synchronous replacement-callback path; teardown replaces a shared byte flag and conditionally destroys the native object when its strong count reaches zero. One callback checks the token before using its stored pointers; its clone retains that guard and is built alongside a copy of the candidate ID. The dispatch-provider pointer is traced to its service-table entry. A registered service-zero candidate now traces configuration ownership into a streaming object: ID at +0x350, guarded wrapper at +0x3a8, and conditional destructor cleanup. Two component cleanup submissions have a completion-counter wait before wrapper destruction; 1,299 pinned instruction checks pass. The notification scheduler handoff now has a 35-instruction pinned probe and unique direct-call path; a provider returns the 32-byte context, while concrete runtime selection and whether cleanup drains running callbacks remain unresolved. This does not establish that those component destructors drain all audio callbacks. On 2026-11-20, the installed Spotify.dll matched the pinned 42,852,224-byte artifact SHA-256; no Spotify process was running and REA had no usable native provider, so this is identity verification only. Runtime provider selection, callback completion, synchronized lifetime, decoder association, integration and transitions remain unverified; see NATIVE_IDENTITY_AUDIT.md |
| Ad/DJ/interstitial isolation | Open | Trustworthy identity plus transition/live evidence |
| Native podcast MP3 capture | Offline inspector only; production capture disabled | Bounded MPEG-1/2/2.5 layout, CRC, reservoir, scalefactor and Layer III Huffman syntax checks cover 36 real mono/stereo CBR/VBR fixtures plus 420 reserved-selector mutations. Runs 217 and 218 passed full CI; run 218 also passed independent RC87 package verification at exact source b93d88d. Syntax traversal does not reconstruct spectral coefficients or establish completeness, provenance, decoder association or capture lifetime. Native capture remains disabled |
| Concurrent capture/cross-format association | RC84 shared-ready rejection and RC85 retention-conflict fix CI/package verified | Late first retention now rejects candidates shared by queued listens, including competing ready captures. Native identity-aware lifecycle, future-listen/preload and live transition evidence remain |
| Playback metadata refresh/instance-bound skip | Partial | RC78 queue fencing and RC79 exact-instance active/final/pending metadata refresh CI/packages verified; native current-track skip remains open |
| Saved-recording metadata refresh/preservation | Offline preparation and RC82 helper deployment verified | Inspection, isolated Ogg/FLAC decoding, minimal text/lyrics policy, output verification and preparation passed CI. RC82 DLL-bound helper packaging and installation passed CI/artifact verification. Local probes demonstrate concurrent ADS, attribute and DACL mutation despite the source lock. Same-file stream swaps preserve tested metadata but expose an empty default stream; even a reader can block publication and rollback. That approach remains disabled. Artwork envelope inventory and RC87 supervised PNG/JPEG decoding are CI/package verified; filesystem metadata preservation, artwork source/replacement policy and production coordinator remain; see METADATA_REFRESH_DESIGN.md |
| Log levels 0/1/2/4 and bounded lanes | RC78 CI/package verified | RC77 test collision corrected in RC78; live acceptance remains separate; both lanes share one disk worker |
| Deterministic sanitizer/fuzz campaign | RC76 campaigns passed | 40,000 seeded iterations plus regressions; does not prove live callback safety |
| NetworkPatch policy | RC83 and RC84 CI/package verified | Explicit default-off startup opt-in, strict bounded INI parsing, preserved external edits and disabled IAT bypass. Upgrade behavior documented. Pinned-client acceptance remains |
| Pinned Spotify live acceptance/stalls | Separate gate | Authorized exact-artifact restart and walkthrough |
| Merge/official release | Separate gate | Review, acceptance and authorization |

Preserve Classic UI, file-based status, Unicode/multiple artists, custom/legacy/
podcast paths, cached PlayerAPI, per-entry UIDs, 1x-30x, Downloads-off effective
1x with selected speed retained, MP3 320 kbps and strict Ogg/FLAC validation.
Only MinGW CI binaries ship. Preserve earlier packages and source archives.

## Offline artwork decoding checkpoint

The bounded PNG decoder passed all four jobs in CI 42481391151 at source
790de51ab4662c57c751320ecf55af210c786415. Independent package verification
matched source/merge trees, scripts, embedded Classic, PE imports, hashes and
helper binding. The DLL, launcher and helper remain identical to CI190. The
package SHA-256 is b5b4378b9ef28b66cbe96452dac1f4687d47a80f26d79fe9759785bbea5633c5.
Ninety PNG layouts and 101 malformed cases run in each job. The preceding run
failed on missing math-library linkage; this run includes the corrected link.

JPEG now has a bounded decoder and regression corpus. The standalone decoder
passed all four jobs in CI 42483537187 at source
4cb2f1dc09dd8965d741b017db26b61f7ba6438e. Each job covers 22 valid/scan-boundary
and 1722 malformed/resource-limit cases. Independent package verification passed;
the DLL, launcher and audio helper match CI190. RC87 subsequently verifies
supervised-worker integration; source/replacement policy remains unfinished.
Progressive JPEG scan-boundary probes demonstrate that valid decoding alone
cannot prove original download completeness. No production
artwork replacement or saved-recording metadata refresh is enabled.

RC87 integrates both image decoders into the build-pinned helper with a distinct
32-byte image reply. The shared supervisor checks the complete reply, retains
source/worker locking and handle restrictions, and enforces cancellation and a
deadline. Artwork has a 4 MiB input cap and 128 MiB process limit in addition to
each decoder's 32 MiB allocation quota. Local Windows diagnostic tests cover
valid/malformed images and supervisor faults; existing audio supervisor tests
also pass. All four jobs passed in CI 42485859840, including 10 valid and 32
malformed/resource-limit images through the actual Windows supervisor plus
reply, resource-limit, handle-isolation, cancellation and deadline faults.
Independent verification matched the source/merge tree, embedded Classic,
scripts, hashes, codec licenses, helper binding and PE dependencies.
Package SHA-256: 5236268bc1cd3f2c478fb151506de95198c975faa8d220f26506e6eb7260201f.
The helper SHA-256 is 16a4edcbf8458acbbc00682123653fe498dbbc49961c471d771fb14469aa6fb0.
Saved-file refresh and artwork replacement remain disabled. The separately
staged RC86 live-acceptance target has not been replaced or installed.

## MP3 reserved Huffman selectors

The offline inspector now rejects pair-codebook selectors 4 and 14 in every
declared region, including empty regions. This is an explicit strict-input
policy; decoder tolerance is not evidence of a supported declaration. The
pinned FFmpeg mpegaudiodec_common.c maps both selectors to table zero, and
mpegaudiodec_template.c can synthesize zero coefficients for that mapping.
Switched blocks have two selectors; the following subblock gains must not be
mistaken for a third. No Huffman payload decoding or production MP3 capture
is enabled by this check.

Local diagnostic tests pass 6,912 selector declarations across all MPEG
versions, granules/channels, long/switched blocks, CRC and fixed-block input.
The real corpus passes 420 reserved-selector mutations while accepting all
36 original encodings and 18 protected PCM-equivalent streams. The existing
scalefactor, Xing, CRC and reservoir checks also pass. All four jobs in CI
42488084676 passed at source 85513d6f3ce650a44172d74910745f534810bcc1.
Each job passed all 6,912 declarations and 420 real-stream selector mutations.
Independent MinGW package verification passed source/merge tree equality,
ZIP/manifest hashes, embedded Classic scripts, codec licenses, helper binding
and PE dependencies. Package SHA-256:
e0b5d47887c0268b381115eacd877cfd1858d1d32cc48e3e137ef098851e05b9.
DLL, launcher and helper are byte-identical to CI201. Evidence and full logs:
outputs/Soggfy-run202-regression-evidence.json and outputs/CI-run202/.

## MP3 protected-frame follow-up

The offline Layer III inspector now validates protected-frame CRC over the
last 16 header bits and complete side information. It rejects coefficient-pair
counts above 288 and switched blocks with type zero. Main audio bytes remain
outside the CRC coverage; passing this inspection does not establish valid
Huffman data, complete playback coverage, gapless timing or native ownership.

Local diagnostic C++ boundary tests and the 36 existing MPEG-1/2/2.5 real
mono/stereo CBR/VBR fixtures pass. Another 18 reservoir-disabled real encodings
are reframed at a larger bitrate to insert CRC and stuffing without removing
compressed bytes. FFmpeg with crccheck+explode independently accepts them and
decodes identical PCM. Header, stored CRC and side-info corruption in middle
frames are rejected by both implementations. Another 72 real-stream mutations
exercise the two side-information constraints with matching rejection causes.
Synthetic tests cover every granule/channel record and every protected bit.
All four jobs passed in CI 42474262462 at source
30281a92f15cb52166b754c98eaf2f1104e3cd97. Each job ran the 36 original
fixtures, 18 protected PCM-equivalence cases and 72 side-information mutations;
the two sanitizer campaigns also completed 40,000 seeded iterations in total.
Independent MinGW package verification matched the source/merge tree, scripts,
hash manifest, helper binding and PE dependencies. The DLL, launcher and helper
are byte-identical to the original RC85 binaries. Package SHA256:
3af36c5c4b03bb236f59c4fbc892c50dfad409bacfb013d60db6dbdbd095b8ad.

Primary implementation cross-check: FFmpeg commit
cc583787bbecd4914fee7c2bf7f09463113822fe, libavcodec/mpegaudiodec_template.c,
handle_crc and Layer III side-information parsing. Retained source SHA256:
ebc2a30146f84bb7bc8cb67ea28cc2af444cdfebd22e4013adbeab6ecf9a5430.
These additions remain offline; no native MP3 capture or production audio
validation was enabled.

## MP3 decoder candidate audit

On November 8, 2026, minimp3 commit
ea99364f61c14656440e8d77e9c233ccf3124633 was evaluated locally, outside the
shipping build. Header SHA256:
57e437c5c1f0e8b243885d3929c8973b5e6c778451e0100ab4251d19915cb3ad.
It is not sufficient as a strict validator through its unmodified public API.

A real MPEG-1 mono encoding was mutated at frame 10, granule zero: the declared
part2_3 length was set to zero while scalefac_compress was set to 15. Its long
block requires 74 scalefactor bits before Huffman data, so the declaration is
inconsistent. The RC86 structural inspector accepts it. minimp3
consumes all 59 frames and returns all 67,968 nominal samples without an empty
decode or skipped frame, just as for the original. Local FFmpeg 9.0.2 also
returns zero without error-level diagnostics, but produces different PCM.
This is a separate limitation from RC86's handling of reported decoder errors.

Source inspection confirms L3_decode has no error return for scalefactor
overrun; L3_huffman restores the declared granule bit position. Counting
decoded samples and forbidding resynchronization cannot establish strict
payload validity. Do not connect this candidate to production validation
without explicit semantic rejection and independent malformed-stream tests.
The reproducible local candidate audit and fixture hashes are preserved in
outputs/Soggfy-MP3-decoder-candidate-audit.json, with the harness under work/.
No decoder dependency, native MP3 publication, or new runtime hook was added.

## MP3 scalefactor-bound follow-up

The offline inspector now rejects granules whose declared part2_3 bit budget
cannot contain their scalefactors. It accounts for all MPEG-1 compression
values and second-granule reuse flags; short blocks do not use those flags.
MPEG-2/2.5 ordinary and intensity-stereo compression ranges use the appropriate
long, short or mixed partition sizes. Intensity coding applies only to the
right channel in joint stereo. No compressed audio is decoded by this check.

Local cross-checking against actual scalefactor consumption in the pinned
minimp3 source passed all 20,480 version/compression/reuse/block/intensity
combinations. Synthetic frame tests exercise exact and one-bit-short budgets,
CRC/non-CRC layouts, every granule/channel and intensity mode isolation.
The real-corpus regression adds 72 impossible scalefactor declarations across
all MPEG versions, mono/stereo and CBR/VBR, while preserving acceptance of the
36 original files and 18 protected PCM-equivalence fixtures. All four jobs
passed in CI 42476996697 at source 2e5e81fd7e6e2b1125b8f2ee16032e4110cd9c53.
Independent MinGW package verification matched the source/merge tree, scripts,
manifest, helper binding and PE dependencies. DLL, launcher and helper are
byte-identical to CI 42475271762. Package SHA256:
03103325ee0a094bc627d6e59bd43773419ced1c5b0f7822bc2eed29286549fb.
Full Huffman semantics, gapless
timing, completeness and capture lifetime remain open; production MP3 capture
is still disabled.

## MP3 Xing/Info extent follow-up

The offline inspector now bounds first-frame Xing/Info optional fields and
compares declared audio-frame and stream-byte counts with observed extents.
Counts exclude ID3 and include the seek frame only in the byte extent. The
seek frame is excluded from reservoir history; the first audio frame cannot
borrow its metadata bytes. Protected seek frames retain the fixed Xing offset
used by LAME and still require a valid MPEG header/side-information CRC.

Local synthetic cases cover all 16 flag combinations, optional-field bounds,
all MPEG versions/channel layouts, protected frames and fixed-block input.
Another 36 real tagged encodings cover mono/stereo and CBR/VBR at all nine
supported sample rates. They pass independent packet-count comparisons, 360
count/truncation/reservoir rejection cases, ID3 exclusion and protected seek
header PCM-equivalence checks. All four jobs passed in CI 42477717796 at source
9b45a527956813bb9b5dbe704396a444691af8bd. Independent package verification
matched the source/merge tree, scripts, manifest, helper binding and PE
dependencies. Package SHA256:
c18a876a3fc7e37f58173f308b9b92b1a6d46ef23e79973a809210e3b9151db2.

These are consistency checks on untrusted declarations. A stripped or rewritten
tag cannot establish completeness; absent counts remain unknown. Nominal sample
counts still include physical metadata frames and are not presentation timing.
Encoder delay/padding, LAME extension CRC, VBRI, iTunSMPB, full Huffman semantics,
provenance and capture lifecycle remain separate work. No native capture enabled.
Primary cross-checks: FFmpeg cc583787bbecd4914fee7c2bf7f09463113822fe,
libavformat/mp3dec.c and mp3enc.c; LAME libmp3lame/VbrTag.c, lame_get_lametag_frame.

## Gapless tag compatibility audit

The local FFmpeg 9.0.2 audit generated 36 real Xing/Info fixtures across all
nine sample rates, mono/stereo and CBR/VBR. In every fixture, declared audio
frames times samples-per-frame minus encoder delay and padding matches the
independently decoded PCM sample count. This does not establish trustworthy
delay/padding for native capture or files with changed metadata.

Only six fixtures match a LAME tag CRC calculated from the MPEG header through
the byte immediately before the stored tag CRC. All 36 match the fixed
190-byte calculation in pinned FFmpeg mp3enc.c (CRC placeholder zeroed when
inside that extent, and zero padding beyond a short seek frame). The six
matching both calculations are MPEG-1 stereo; the other layouts place the
CRC earlier. Requiring just the LAME field-boundary checksum would reject
these 30 otherwise decodable local FFmpeg fixtures. No permissive production
fallback has been introduced; extension compatibility remains explicit work.

Evidence and fixture hashes: outputs/Soggfy-MP3-gapless-tag-audit.json.
Harness: work/probe_mp3_gapless.py; CRC oracle includes the CRC-16/ARC standard
check vector. Pinned mp3enc.c SHA256:
8dec50d701aafec3b1d81fb47ad1a9e3144938cbcf776a5f5633d0b091883f33.

## Independent decode fixture correction

Positive FFmpeg fixture generation, probing and decoding must now produce no
error-level diagnostics, even with a zero exit code. Both MP3 and metadata
refresh harnesses exercise a zero-exit error process to check this requirement.
Native test programs retain their own pass/fail assertions; debug libFLAC may
print normal rewind messages while they exercise expected failure cases.

This exposed malformed artwork in the real metadata fixtures: the synthetic
"opaque" picture comment produced an FFmpeg error even though decoded audio
matched. Real fixtures now contain a generated valid 1x1 PNG, independently
decoded to the expected RGB pixel before and after refresh. Malformed artwork
preservation remains covered by synthetic container tests. All 12 real Ogg/FLAC
cases pass locally through isolated validation and preparation, with identical
PCM, preserved artwork pixels and clean FFmpeg diagnostics. The complete MP3
corpus also passes the stronger harness. CI run 42479107718 passed native,
Windows and both sanitizer jobs. Source 4bd96eccaf1dd3840cf602e1b068062c410fccec
and CI merge e8e0e63a209a9a144f40dcf14823ab76c1082277 share tree
1bc28a14d7f0e18cc7a9dae15ed7da1209322609. Independent package verification
passed for SHA256
74c1bee5a5640646e0558e4ddef8dea7f342db5fb79b2e6790a57bbf821030ec.
DLL, launcher and helper are byte-identical to CI190. These are fixture/evidence
corrections; runtime validation and the disabled metadata refresh coordinator
have not changed. CI193 exposed a harness mistake: requiring clean stderr from
native debug programs rejected normal libFLAC rewind messages. CI194 fixes that
by applying the clean-diagnostic requirement to every FFmpeg operation only.

## MP3 gapless trim metadata follow-up

The offline Xing/Info parser now recognizes bounded nine-byte encoder identifiers
with the LAME-compatible delay/padding fields (LAME, Lavf and Lavc). It reports
the observed audio-frame sample extent after the declared trim and rejects a
declaration whose combined trim exceeds those frames. This remains untrusted tag
metadata and does not establish a valid compressed payload, complete recording,
or production capture readiness. Native cases cover MPEG-1/2/2.5, mono/stereo,
protected/unprotected frames, all three identifiers, a truncated extension, and
an impossible trim. The independent FFmpeg integration corpus confirms parsed
delay/padding against decoded PCM length for all 36 Xing/Info fixtures. Both the
native suite and complete MP3 integration corpus passed locally under UBSan;
`git diff --check` and Python syntax validation passed. ASan and CI have not run
for these uncommitted changes.

## MP3 VBRI extent follow-up

The offline Layer III inspector now recognizes the fixed-offset VBRI header,
bounds its optional TOC within the first frame, and checks its declared stream
byte and audio-frame counts against observed extents. As with Xing/Info, the
VBRI metadata frame is excluded from reservoir history. FFmpeg's parser treats
the VBRI frame count as audio frames and skips the metadata frame when deriving
duration, while physical frame and nominal-sample totals here still include it.
This cross-check follows FFmpeg
cc583787bbecd4914fee7c2bf7f09463113822fe, which reads VBRI at frame offset 36.

New C++ cases exercise all supported MPEG versions, mono/stereo, protected and
unprotected frames, version/count errors, malformed table dimensions,
truncated header/table bounds, and reservoir isolation. The integration harness
also converts 36 FFmpeg-encoded Xing/Info seek frames to synthetic VBRI headers
and checks native inspection, FFprobe packet counts, untrimmed frame-PCM
equivalence (the Xing/LAME gapless extension is intentionally removed), and
malformed-count/table rejection for 216 bad VBRI declarations. A
local interoperability spot-check parsed and decoded one 16-frame MPEG-1
stereo stream (3,551 bytes) after VBRI retagging. An independent FFmpeg/FFprobe
matrix then passed all 36 rate/channel/CBR/VBR combinations: packet counts and
decoded PCM match with automatic Xing/LAME gapless trimming disabled on both
streams. This comparison intentionally isolates frame audio because retagging
removes the Xing/LAME delay/padding extension. These are synthetic VBRI tags,
not output from a VBRI encoder. The native C++ suite was compiled with the
checksum-verified LLVM-MinGW 2026-11-17 toolchain (Clang 23.1.6) and passed;
the complete FFmpeg integration harness also passed, including the VBRI matrix.
The portable compiler lived in a task-specific temporary folder and was not
installed system-wide. On November 20 the current worktree was recompiled with
`-std=c++17 -Wall -Wextra -Werror`; the native suite passed, followed by the full
integration harness against FFmpeg/FFprobe 9.0.2. This rerun passed the complete
36-stream corpus, 216 malformed VBRI declarations, existing Xing and reservoir
checks, CRC and side-information mutations, and clean-diagnostic fixture guard.
`git diff --check` also passes. UndefinedBehaviorSanitizer coverage passes for
the same native suite and full integration harness.
AddressSanitizer and the repository's seeded sanitizer campaign remain pending; the
available Windows LLVM-MinGW distribution has no compatible AddressSanitizer runtime.
Spectral reconstruction and full Huffman semantic validation, recording
completeness/provenance and capture lifecycle remain open, and production MP3
capture remains disabled. Gapless trim parsing is a bounded metadata check
only. The bounded syntax traversal described in the following follow-up does
not close those remaining validation requirements.

## MP3 Huffman payload syntax follow-up

The offline Layer III inspector now traverses bounded pair-codebook payloads,
including linbits escapes and sign bits, followed by count1 symbols and their
sign bits. It applies each granule's declared bit budget and selects Huffman
regions across long, start, stop, ordinary short and mixed-block boundaries.
Focused tests check exact and one-bit-short limits for table 16 and 31 escapes
and both count1 tables, plus region crossings in all switched-block layouts.
This establishes bounded syntax traversal; it does not reconstruct spectral
coefficients or establish whole-recording completeness, provenance or capture
lifecycle safety. Production MP3 capture remains disabled.

The native suite and full FFmpeg/FFprobe 9.0.2 integration corpus passed for
both the strict C++17 build and the UBSan build. The corpus covered 36 real
MPEG-1/2/2.5 mono/stereo CBR/VBR configurations, 420 reserved-selector
mutations, protected-frame PCM comparisons, and the existing reservoir, CRC,
Xing/VBRI, side-information and scalefactor checks. `git diff --check` passed.
AddressSanitizer and the repository's seeded sanitizer campaign were not rerun
for this follow-up; no CI/package or live-client acceptance is claimed.

CI and package verification follow-up for commit
310bc7d18a2aaf39193db5b58149f3e237b2a154: all four jobs passed in run 217
(44725198734), including native tests, both 20,000-iteration seeded ASan/UBSan
campaigns, and Windows release packaging. GitHub associated artifact
14625055959 with that exact commit. Independent verification passed outer and
inner ZIP integrity, all seven manifest hashes, required-content and helper
digest binding checks, AMD64 PE/import checks, and normalized source comparison
for all 27 packaged text/source files. The outer artifact is 3,309,781 bytes,
SHA-256 da8e88e574932dcad1e8458cd6a2b8b469cc2145f5c3e61d1a97620460829757; the
inner RC87 package is 3,311,717 bytes, SHA-256
4b31f1bedf69a42824540ca0b697f9c760f524b0c97f76bf735f8db465a416bb. The
reproducible verifier and result are in outputs/verify_run217.py and
outputs/Soggfy-run217-mp3-evidence.json. These checks establish CI/package
provenance for the offline inspector changes; they do not establish spectral
reconstruction, recording completeness, live-client acceptance, or production
capture readiness. PR #64 remains open and unmerged.

## Live desktop recheck — November 29, 2026

A resumed live check was attempted against the installed Windows Spotify client
after CI/package run 294 passed. The client exposed
`xpui.app.spotify.com/index.html` (the modern UI) on playlist `Trial Stuff`;
the Classic-only `Generate M3U` action and save dialog were not available.
Pressing `Soggfy settings` produced no visible change. The player showed
`Cry for You` paused at 0:02, so playback-identity, track-transition,
capture-completion, ad/DJ isolation, exact-instance skip, and save-dialog checks
were not exercised.

`Soggfy.log` shows configuration enabled at 12:40:21Z and changed to
`enabled=0 downloads=0` at 12:45:22Z. Its last successful `publish_done` is
historical (`TOTO - Africa`, 12:24:01Z), before this resumed check. Diagnostics
continued with metadata and modern-UI/disk-index messages through 12:48:00Z;
neither log contains an explicit callback-drain or shutdown marker, so callback
teardown acceptance is still unverified. Historical captures are not counted as
new test results.

Spotify was closed on November 29, 2026, and all 10 pre-test snapshot files
listed in `outputs/live-test-preinstall-294/manifest.json` were restored to
their recorded source paths and verified against their original lengths and
SHA-256 hashes. This records the live test outcome; CI/package success does not
equal live-client acceptance. PR #64 remains open and unmerged; release remains
a separate gate.

## CI run 296 and independent package verification — November 29, 2026

The documentation-only PR head `243ff79bc5c98b86bdfc5e001639243d653e7a1f`
passed all four jobs in [CI run 296](https://github.com/wefalltomorrow/Soggfy/actions/runs/46267978062): native tests, both seeded 20,000-iteration ASan/UBSan campaigns,
and Windows regression/build/package checks. The workflow artifact (ID
`15312928986`) is 3,351,051 bytes with SHA-256
`eeafeda1018a9a14472f0ff1fcd4c1a517cc042b6dab7fc5ae1dece3707eec0f`. Its
RC88 package is 3,353,303 bytes with SHA-256
`dcc480c004dc337c54dbbf77542499b061c8627f8bec3626d08756a5ec8a86e5`.

Independent verification passed outer and inner ZIP integrity, safe-path checks,
all seven manifest hashes, required-content checks, validation-helper digest
binding, AMD64 PE32+ and import checks, exact head/parent checks, and all 27
packaged source/text comparisons against the tested revision. The release DLLs
and launcher are byte-identical to the run-294 package. This confirms CI and
package integrity; it does not close the live Spotify acceptance items above.
The verifier and evidence report were retained in the local checkout's
`outputs/` directory. PR #64 remains open and unmerged; merge and official
release remain separate gates.

## CI run 298 and independent package verification — November 29, 2026

PR head 1ac288882ce765dc9ea14e34aac03708cce21055 passed all four jobs in
[CI run 298](https://github.com/wefalltomorrow/Soggfy/actions/runs/46273098111):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks. The tested commit's parent is
fdf4ffabe6e96f83e188becd86b3460252387e69; this documentation refresh changes
only README.md and MILESTONES.md.

The workflow artifact (ID 15315656717) is 3,351,729 bytes with SHA-256
4899b632e5e0114fb2abd848911e7d266257d482e9181cf85868e22c505cf531. Its RC88
package is 3,353,945 bytes with SHA-256
a78310495f8f584e11d1138481e2c78adc63d7197a0bf16ad2f74a63f0c048f5.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required-content checks, helper digest binding, AMD64
PE32+ and import checks, exact source head and parent, and all 27 packaged
source/text comparisons. The embedded Classic M3U fix passed inspection, and
the three release binaries match the run-294 package byte-for-byte. The
reproducible verifier and report are in outputs/verify_run298_independent.py
and outputs/Soggfy-run298-package-evidence.json; downloaded package artifacts
are retained alongside the earlier run evidence.

These checks establish CI and package provenance. They do not close the live
Spotify acceptance items recorded above: provider selection and decoder-to-
playback-instance attribution, callback drain and synchronized teardown,
ad/DJ/interstitial isolation through transitions, exact-instance skip, or the
post-fix Classic Generate M3U save-dialog flow. Native podcast MP3 publication
and saved-recording metadata refresh remain disabled pending ownership,
provenance, completeness, preservation, and lifecycle evidence. PR #64 remains
open and unmerged; live installation, merge, and official release remain
separate gates.

## CI run 299 and independent package verification — November 30, 2026

PR head 5f0cc0e23afa3739bcd79b8dc4c9e213e3244254 passed all four jobs in
[CI run 299](https://github.com/wefalltomorrow/Soggfy/actions/runs/46275082501):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks. Its parent is 1ac288882ce765dc9ea14e34aac03708cce21055.

The workflow artifact (ID 15316641607) is 3,352,367 bytes with SHA-256
aff097ae7c60ac2ca5ab56219f5748d9fbc3c9a5375c5509d01faa1346770415. Its RC88
package is 3,354,566 bytes with SHA-256
8fcb7f41550995314b257dc5da16368e119ae21321759c5ee2a4d8fb4c6d4113.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required-content checks, validation-helper binding,
AMD64 PE32+ and imports, exact source head and parent, and all 27 packaged
source/text comparisons. The embedded Classic M3U fix passed inspection; all
three release binaries match the run-294 package. The verifier and evidence
are retained in outputs/verify_run299_independent.py and
outputs/Soggfy-run299-package-evidence.json.

This confirms the sanitizer, regression, and package checks for this PR head.
It does not provide the remaining live evidence listed above for decoder-to-
playback-instance ownership, callback drain and teardown, ad/DJ/interstitial
isolation, exact-instance skip, or the Classic Generate M3U save dialog.
Native podcast MP3 publication and saved-recording metadata refresh remain
disabled. Live installation, merge, and official release remain separately
gated.

## CI run 300 and independent package verification — November 30, 2026

Code commit 40234e9ffd126b2588a349fa739613937bcce9df, parent
5f0cc0e23afa3739bcd79b8dc4c9e213e3244254, passed all four jobs in
[CI run 300](https://github.com/wefalltomorrow/Soggfy/actions/runs/46341401035):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks.

The workflow artifact (ID 15342727470) is 3,352,630 bytes with SHA-256
b9f46622d729644560856856a041ee9652d092c4fd6d71cc64638e8ad9beb78d. Its RC88
package is 3,354,826 bytes with SHA-256
60f8d441b9b3958895161787c405d3c942ef46217b682ed082a3fe954bf70600.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required content, validation-helper digest binding,
AMD64 PE32+ and import checks, exact source head and parent, and all 27 packaged
source/text comparisons. The embedded Classic M3U fix passed inspection; all
three release binaries match the run-294 package. The verifier, evidence report,
downloaded workflow artifact, and extracted RC88 package are preserved in
outputs/verify_run300_independent.py, outputs/Soggfy-run300-package-evidence.json,
outputs/Soggfy-Windows-x64-run300.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run300.zip.

This verifies CI and package integrity for the tested code commit; it does not
provide the outstanding live-client evidence for provider selection and
decoder-to-playback-instance ownership, callback drain and synchronized
teardown, ad/DJ/interstitial isolation through transitions, exact-instance
skip, or the post-fix Classic Generate M3U save dialog. Native podcast MP3
publication and saved-recording metadata refresh remain disabled pending
ownership, provenance, completeness, preservation, and lifecycle evidence.
PR #64 remains open and unmerged; live installation, merge, and official
release remain separately gated.

## CI run 301 and independent package verification — November 30, 2026

The documentation-only PR commit 5bce5de8b82e927c55ac9ed99035053504c439c1,
parent 40234e9ffd126b2588a349fa739613937bcce9df, passed all four jobs in
[CI run 301](https://github.com/wefalltomorrow/Soggfy/actions/runs/46343128444):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks.

The workflow artifact (ID 15343277767) is 3,353,005 bytes with SHA-256
2d9cd520e8561973799667ee65339c521757770573f6a6b92866dd558cfaa6a8. Its RC88
package is 3,355,215 bytes with SHA-256
bacca2c8f2cd0f6f7925120cb17d51f671ff59477ca29ea84cfafd11a2662c0b.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required content, validation-helper digest binding,
AMD64 PE32+ and import checks, exact source head and parent, and all 27 packaged
source/text comparisons. The embedded Classic M3U fix passed inspection; all
three release binaries match the run-294 package. The verifier, evidence report,
downloaded workflow artifact, and extracted RC88 package are preserved in
outputs/verify_run301_independent.py, outputs/Soggfy-run301-package-evidence.json,
outputs/Soggfy-Windows-x64-run301.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run301.zip.

These checks confirm CI and package integrity, not live Spotify acceptance.
Provider selection and decoder-to-playback-instance ownership, callback drain
and synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and the post-fix Classic Generate M3U save dialog remain
unverified. Native podcast MP3 publication and saved-recording metadata refresh
remain disabled pending ownership, provenance, completeness, preservation, and
lifecycle evidence. PR #64 remains open and unmerged; live installation, merge,
and official release remain separately gated.

## CI run 315 and independent package verification — November 30, 2026

Documentation checkpoint commit 40b2f96a1e5ecd3f8c732c742b893b907d5cdf66
(parent 7c939f8fa7b4fa759d17f781a17d8afad444c109) passed all four jobs in
[CI run 315](https://github.com/wefalltomorrow/Soggfy/actions/runs/46416198247):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and the Windows
regression/build/package suite.

Independent verification passed for Actions artifact 15378093430 (3,359,853
bytes; SHA-256
d370548b57c48a1796ddd27a17e19bbea0c5ffe680090f615a0508adf96a8e09) and its
RC88 package (3,362,575 bytes; SHA-256
6d5736fc859ade0405dc8f3874634868479c2e0411a9518004c50e74d59be345). The
outer and inner ZIPs passed integrity checks; package paths were safe; all
seven manifest hashes, required content, helper binding, AMD64 PE32+ metadata
and imports, exact head and parent, all 27 packaged source/text comparisons,
and the embedded Classic M3U fix passed. The 35-entry package contains the
expected seven manifest entries. All three release binaries match the run 314
package byte-for-byte. The reproducible verifier, evidence report, downloaded
artifact, and extracted RC88 package are retained under outputs/ as
verify_run315_independent.py, Soggfy-run315-package-evidence.json,
Soggfy-Windows-x64-run315.zip, and
Soggfy-v3.0.0-rc.88-Windows-x64-run315.zip.

This is CI and package evidence, not live Spotify acceptance. Pinned-client
provider selection, decoder-to-playback ownership, callback drain and
synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and live acceptance of the Classic Generate M3U save
dialog remain unverified. Spotify 1.3.11 and 1.3.12 fail the current capture
signature and playback-speed checks; 1.3.10 still lacks an exact DLL audit.
Native podcast MP3 publication and saved-recording metadata refresh remain
disabled pending ownership, provenance, completeness, preservation, and
lifecycle evidence. PR #64 remains open and unmerged; live installation, merge,
and official release remain separately gated.

## CI run 302 and independent package verification — November 30, 2026

The documentation-only commit c987ebc9a2ca518149def28814af6436132d72b5,
parent 5bce5de8b82e927c55ac9ed99035053504c439c1, passed all four jobs in
[CI run 302](https://github.com/wefalltomorrow/Soggfy/actions/runs/46345041263):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks.

The workflow artifact (ID 15344177227) is 3,353,275 bytes with SHA-256
0f8f55e0ad46166ac50707ae698bf9ddd1ae57aaa9cc66adc42a3621cc4b3f2f. Its RC88
package is 3,355,478 bytes with SHA-256
338ff1f44c94533c3e4cfa65a1c323bdcb80ec7cc51d8f7abb8d57b602bb6f36.
Independent verification passed outer and inner ZIP integrity, safe paths, all
seven manifest hashes, required content, validation-helper digest binding,
AMD64 PE32+ and import checks, exact source head and parent, and all 27 packaged
source/text comparisons. The embedded Classic M3U fix passed inspection; all
three release binaries match the run-294 package. The verifier, evidence report,
downloaded workflow artifact, and extracted RC88 package are preserved in
outputs/verify_run302_independent.py, outputs/Soggfy-run302-package-evidence.json,
outputs/Soggfy-Windows-x64-run302.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run302.zip.

These checks confirm CI and package integrity, not live Spotify acceptance.
Provider selection and decoder-to-playback-instance ownership, callback drain
and synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and the post-fix Classic Generate M3U save dialog remain
unverified. Native podcast MP3 publication and saved-recording metadata refresh
remain disabled pending ownership, provenance, completeness, preservation, and
lifecycle evidence. PR #64 remains open and unmerged; live installation, merge,
and official release remain separately gated.

## CI run 303 and independent package verification — November 30, 2026

The PR-head documentation commit 895f309e469cdb0988eb250ec272c92446082d07,
parent c987ebc9a2ca518149def28814af6436132d72b5, passed all four jobs in
[CI run 303](https://github.com/wefalltomorrow/Soggfy/actions/runs/46346681109):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
release/build/package checks.

Independent verification of workflow artifact 15344568822 passed. The outer
artifact is 3,353,466 bytes (SHA-256
121303023652e70fcf3e67f233b034238046a9abf67e5d51fb1de647accee860); its RC88
package is 3,355,673 bytes (SHA-256
1a0bda331509c22c4c2cac614d27e150e3d051cc6f8f67952d6e0af6b7cf7980). Checks
passed for outer and inner ZIP integrity, safe paths, all seven manifest
hashes, required content, validation-helper digest binding, AMD64 PE32+ and
imports, exact source head and parent, all 27 packaged source/text comparisons,
and the embedded Classic M3U fix. All three release binaries match the run-294
package. The verifier, evidence report, workflow artifact, and extracted RC88
package are retained in outputs/verify_run303_independent.py,
outputs/Soggfy-run303-package-evidence.json,
outputs/Soggfy-Windows-x64-run303.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run303.zip.

These checks confirm CI and package integrity, not live Spotify acceptance.
Provider selection and decoder-to-playback-instance ownership, callback drain
and synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and the post-fix Classic Generate M3U save-dialog flow
remain unverified. Native podcast MP3 publication and saved-recording metadata
refresh remain disabled pending ownership, provenance, completeness,
preservation, and lifecycle evidence. PR #64 remains open and unmerged; live
installation, merge, and official release remain separately gated.

## CI run 312 and independent package verification — November 30, 2026

PR head `d18cab1197ef01dfee2d45cb2029098dfc2c6b9f` (parent
`de906343f56b5f996f72fd5dd673431c3b66c567`) passed all four jobs in
[CI run 312](https://github.com/wefalltomorrow/Soggfy/actions/runs/46387385524):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15361908601 (3,356,825
bytes; SHA-256
`bc1e4b25a7b75a6efc6611faffbf390de272941ad9f6771880ee484c99cd7382`) and its
RC88 package (3,359,303 bytes; SHA-256
`dce3bf01e5e484f7a372e15008044fefb82bc8a61fd145b8b3b92fa9ddb62ec4`). Checks
covered outer/inner ZIP integrity, safe paths, all seven manifest hashes,
required content, validation-helper binding, AMD64 PE32+ metadata/imports,
exact head and parent, all 27 packaged source/text comparisons, and the
embedded Classic M3U fix. All three release binaries match run 311 byte-for-byte.
The run-307/run-308 binary difference remains unexplained because exact MSYS2
package revisions were not recorded. Evidence is retained in
`outputs/verify_run312_independent.py`,
`outputs/Soggfy-run312-package-evidence.json`,
`outputs/Soggfy-Windows-x64-run312.zip`, and
`outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run312.zip`.

This verifies CI and package provenance, not live Spotify compatibility.
Provider selection, decoder-to-playback ownership, callback drain and
synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and live acceptance of the post-fix Classic Generate M3U
save dialog remain unverified. Native MP3 publication and saved-recording
metadata refresh remain disabled pending ownership, provenance, completeness,
replacement-preservation, and lifecycle evidence. PR #64 remains open and
unmerged; live installation, merge, and official release remain separately
gated.

## CI run 311 and independent package verification — November 30, 2026

PR head de906343f56b5f996f72fd5dd673431c3b66c567 (parent
65e4b9e43da429f006df032afe64cbc3560e5188) passed all four jobs in
[CI run 311](https://github.com/wefalltomorrow/Soggfy/actions/runs/46380686794):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks.

Independent verification passed for Actions artifact 15358818776 (3,355,393
bytes; SHA-256
da4ce819352c56bff68906c45871c2aa86003d77aa00342ac4e04ecad79ea0a3) and its
RC88 package (3,357,782 bytes; SHA-256
0bc05169bf112d2212b3847d98d690fd9d432f771db56c4c0e04241ca0fa6f57). Outer
and inner ZIP integrity, safe paths, all seven manifest hashes, required
content, validation-helper binding, AMD64 PE32+ metadata/imports, exact head
and parent, all 27 packaged source/text comparisons, and the embedded Classic
M3U fix passed. The verifier and evidence are retained in
outputs/verify_run311_independent.py and
outputs/Soggfy-run311-package-evidence.json; the downloaded artifact and RC88
package are also preserved under outputs/. All three release binaries match
run 309 byte-for-byte. The earlier run-307/run-308 binary difference remains
unexplained because the exact MSYS2 package revisions were not captured.

This verifies CI and package integrity, not live Spotify acceptance. Provider
selection and decoder-to-playback-instance ownership, callback drain and
synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and the post-fix Classic Generate M3U save dialog remain
unverified. Native MP3 publication and saved-recording metadata refresh remain
disabled pending identity, provenance, completeness, preservation and lifecycle
evidence. PR #64 remains open and unmerged; live installation, merge and
official release remain separately gated.

## Spotify installer identity clarification — November 30, 2026

Read-only inspection found two Spotify AB-signed installer stubs in
outputs/spotify-1.3.12.2778-readonly/. The file named
spotify_installer-1.3.12.2778.g3410aa379d36-x64.exe has ProductVersion
1.3.12.2778.g3410aa379d36 and SHA-256
afd527ae27a4ff3e654e9e5fbf297735e3135b10dc0dc3bfe4ed52ee58dae37b. The
SpotifyFullSetupX64.exe file has ProductVersion 1.3.11.2657.gab535a3f4acc and
SHA-256 d3bec6eb33e9216e755783f8a821d90d374172b5f322826110f84dc6614a97f8.
Neither installer was run. 7-Zip listed both as PE executables; isolated
extraction produced PE sections plus an opaque appended payload that 7-Zip
could not open as an archive. No client Spotify.dll was extracted. A read-only
scan of the local Spotify install/update locations found only the pinned
1.3.1.234 Spotify.dll. The preserved installer and extraction directories are
unchanged evidence; the folder name alone is not client-version evidence.
Soggfy remains unvalidated on 1.3.10, 1.3.11, and 1.3.12, and playback speed
remains pinned to 1.3.1.234.g59d6bf59. Enabling a newer build still requires
its exact client DLL, static hook/layout validation, and Soggfy runtime evidence
for ownership, transitions, teardown, skip, and Classic behavior. This finding
does not authorize live installation, PR merge, or release.

## Pinned Spotify capture and speed signature audit — November 30, 2026

Read-only static audit of the installed Spotify x64 1.3.1.234.g59d6bf59
Spotify.dll (42,852,224 bytes; SHA-256
210dcf0de1d9641e7860a183205e20bc4d55e659994a4f73f9d9412ddd0e516f) confirmed
PE machine AMD64 and image size 0x2917000. Each of Soggfy's six capture byte
patterns had exactly one match in an executable section. Each match was
contained in exactly one x64 exception-table function, with the expected
function-size range; the target RVAs also passed the discovery code's ordered
layout-gap checks:

| Target | Function RVA | Gap from prior target |
| --- | ---: | ---: |
| FLAC error | 0xE959D0 | — |
| FLAC init | 0xE95F2C | 0x55C |
| FLAC read | 0xE9663C | 0x710 |
| FLAC frame | 0xE969F4 | 0x3B8 |
| Format sniff | 0xE9C550 | 0x5B5C |
| Ogg page seek | 0xEBEF18 | 0x229C8 |

The playback-speed dispatcher fingerprints matched at 0xE9B3A0, 0xE9B518,
and 0xE9B5AB, and the decoder identity string matched at 0x1AA55A8. This is
static binary evidence that the pinned client satisfies Soggfy's implemented
discovery checks. It does not establish callback ABI correctness, playback or
decoder ownership, transition/ad isolation, synchronized shutdown, or live
capture; the supplied latest diagnostics show no active decoder calls. At the
time of this pinned-only audit, exact Spotify 1.3.10, 1.3.11, or 1.3.12
client DLLs were not available. A later direct audit of 1.3.11 and 1.3.12 is
recorded below; no newer build was enabled or runtime-tested. PR #64 remains
open; installation, merge, and release remain separately gated.

## Exact Spotify 1.3.11 and 1.3.12 client DLL audit — November 30, 2026

Read-only inspection and independent static PE/signature analysis covered the
exact x64 Spotify.dll files recovered for 1.3.11.2657 and 1.3.12.2778. The
1.3.11 file is 44,248,448 bytes, SHA-256
`d9ac71e4f5e411c26158c429fdce09b4b3027ee0b685c74f4d95efaba7531810`; the
1.3.12 file is 46,671,232 bytes, SHA-256
`ac10967ba9a920243a1bec9db4f443283c41338c2df27f43c94dcdf1f78db3bd`. Both
are AMD64 PE images. All six current Soggfy capture patterns produced zero
matches in executable sections in both files. Playback-speed constructor
discovery and fixed pinned-client decoder identity/layout checks also failed
for both. Keep capture and speed disabled for these builds. Spotify 1.3.10
still has no exact client DLL audit. Floggfy v1.4.2's upstream hook claims do
not substitute for Soggfy-specific ABI, ownership, transition, and lifecycle
evidence. Raw audit details remain preserved in
`outputs/spotify-client-static-audit-20261130.json`.

## CI run 314 and independent package verification — November 30, 2026

PR head 7c939f8fa7b4fa759d17f781a17d8afad444c109 (parent
0cde27e086565aa239fdd9b73bb0b1fc8b2ebee2) passed all four jobs in
[CI run 314](https://github.com/wefalltomorrow/Soggfy/actions/runs/46412417142):
native tests, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows
regression/build/package checks. The source commit adds the metadata-identity
fixture isolation to the tested branch.

Independent verification passed for Actions artifact 15375703851 (3,359,197
bytes; SHA-256
85ba096717476f775deadb8b454f6dafd3551716c2410637dfae59eb9683cb61) and its
RC88 package (3,361,923 bytes; SHA-256
56f4984f84fa30a5f650564af30bd29663224e169d103e998aff15dccd95d342). The
outer and inner ZIPs passed integrity checks; package paths were safe; all
seven manifest hashes, required content, validation-helper binding, AMD64
PE32+ metadata/import checks, exact head and parent, all 27 packaged source/
text comparisons, and the embedded Classic M3U fix passed. The package contains
35 entries. The helper SHA-256 is
e6ff0ef534ee3060d3928a2ebe25b0ffb1be04fdaea89aed4017b38af1bf7900. The
reproducible verifier, JSON evidence, downloaded artifact, and extracted RC88
package are retained in outputs/verify_run314_independent.py,
outputs/Soggfy-run314-package-evidence.json,
outputs/Soggfy-Windows-x64-run314.zip, and
outputs/Soggfy-v3.0.0-rc.88-Windows-x64-run314.zip.

Compared with run 312, the Soggfy DLL hashes differ while the launcher
executable is byte-identical. The source interval contains product changes in
native/metadata_bridge.cpp and native/ui/classic_m3u.js, alongside related
maintenance, installer, and regression changes; this run-312-to-314 difference
is consistent with the intervening source revision. The older run-307/run-308
binary difference remains unexplained because exact MSYS2 package revisions
were not captured.

This verifies CI and package provenance, not live Spotify compatibility. The
pinned Windows x64 Spotify 1.3.1.234 target has static signature evidence, but
live provider selection, decoder-to-playback ownership, callback drain and
synchronized teardown, ad/DJ/interstitial isolation through transitions,
exact-instance skip, and acceptance of the Classic Generate M3U save dialog
remain unverified. Exact Spotify 1.3.11 and 1.3.12 DLLs fail the current
capture-signature and playback-speed checks; 1.3.10 still lacks an exact DLL
audit. Native podcast MP3 publication and saved-recording metadata refresh
remain disabled pending ownership, provenance, completeness, preservation, and
lifecycle evidence. PR #64 remains open and unmerged; live installation, merge,
and official release remain separately gated.

## Live playback identity and decoder smoke test — December 2, 2026

With the authorized RC88 candidate loaded in Spotify, playback moved from “There Are Worse Games To Play/Deep In The Meadow/The Hunger Games Suite” (James Newton Howard) to “Fantastic Garden” (Bruno Coulais) after invoking Spotify’s Next control. Spotify’s current-track UI and fresh diagnostics agree on the new track. Diagnostics report exact_identity=1, progressing media position and Ogg page counters, enter_delta=87, exit_delta=87, inflight=0, and bad_output_delta=0 across repeated decoder probes. This is a positive playback/capture smoke test for the new track and track change. The logs do not establish which exact pages belonged to each side of the transition or prove absence of all boundary contamination; no clean-separation claim is made. Ad/DJ isolation, restart teardown/reload, exact-instance skip, and the Classic Generate M3U save dialog remain pending.

## Spotify restart and post-relaunch decoder check — December 2, 2026

Spotify was closed through its normal window control path and the process exited. The final pre-exit diagnostic probe had enter=176689, exit=176689, inflight=0, enter_delta=79, exit_delta=79, and bad_output_delta=0. After relaunching Spotify, the Soggfy UI again reported downloads enabled and restored the prior “Fantastic Garden” playback position. Resuming playback produced fresh post-relaunch diagnostics: media position advanced with exact_identity=1, and a decoder probe reported enter=539, exit=539, inflight=0, enter_delta=89, exit_delta=89, pcm_decoded_delta=182272, and bad_output_delta=0. This verifies native decoder activity resumed after restart. The currently restored track was ineligible for a new capture (eligible=0, active=0), so this does not verify a new file save. No explicit teardown event marker was emitted; synchronized destruction beyond the observed drained callbacks remains unproven.
## Classic playlist header M3U regression — December 2, 2026

A live check on the 2,185-track “Tunes” playlist showed that its header More options menu omitted Generate M3U and was treated as a track menu. The regression test reproduces the header button carrying both the playlist context URI and a nested now-playing track URI. The fix identifies the collection header by its accessible label and page heading, then uses the playlist/album URI from React context or the route; row-menu targeting remains unchanged. All 16 local JavaScript regression tests and injected-UI syntax checks passed. Windows CI run #333 and independent package verification passed for the exact PR head; the live menu/save-dialog retest also passed, as recorded below.

## CI run 333 and Classic Generate M3U live acceptance — December 2, 2026

Current PR head `06c09234097a959bfdc25f9074779a4973b11716` passed all four CI jobs in [run #333](https://github.com/wefalltomorrow/Soggfy/actions/runs/46891469652). Independent verification passed for artifact 15611661768 (3,368,360 bytes; SHA-256 `8f3a7c27dce9ad3b5411aed4a17da616f6ef8e2810aa85f1f2accf3d90884219`) and the 35-member `Soggfy-v3.0.0-rc.88-Windows-x64.zip` (3,370,613 bytes; SHA-256 `ade6990f6bed3a248ae713eea768fddb34632932f7ec26549a744f273ab8200c`). ZIP integrity and safe unique paths, seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and 27 packaged source/text files matching the exact PR head passed. Evidence is retained in `outputs/Soggfy-run333-package-evidence.json`.

The live playlist-header menu opened the save dialog and exported `Soggfy-PR64-Tunes-20261202.m3u8` (2,037 bytes; SHA-256 `042AAF283D5D89C3CF73F812C2AC42C7374350CEA4CE0067269ECC0C5D8D5274`). The playlist contains 25 entries; all 25 referenced audio files exist in the configured music folder. This closes the Classic Generate M3U menu/save-dialog acceptance item.

## Exact-recording downloaded-track skip acceptance — December 3, 2026

The December 2 live log records a complete capture of Richard Strauss’s “Also sprach Zarathustra, Op. 30: I. Prelude. Sonnenaufgang,” publishes to the collision-safe .o.ogg native path, then reports “finished ... (already downloaded).” That maps to the existing .o.mp3 output. Its embedded SPOTIFY_URI is spotify:track:43YwOmGUOS3zzGvj1Feszb, matching the native recording’s Spotify URI and the canonical Spotify track URL in the adjacent older file. The existing MP3’s identity tag and November 30 modification time confirm it was retained rather than replaced. In code, the retry path verifies the locked native source identity, fully decodes the existing output with FFmpeg, checks that output’s Spotify URI against the expected recording identity, and only then returns Skipped; Publish logs the already-downloaded completion only for a non-empty skipped result. This closes the exact-recording skip acceptance item for this track. It does not establish ad/DJ/interstitial isolation, callback drain and synchronized shutdown, or stalled-playback recovery, which remain open.

## CI run 340 and independent package verification — December 3, 2026

Current PR head 48daf47269e74822bee69b7b05b7cdb25ee25efd (parent 36ddd6470d3767cc09cdf250574bb8a856719149) passed all four jobs in [CI run 340](https://github.com/wefalltomorrow/Soggfy/actions/runs/47042881233): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15689089192 (3,374,575 bytes; SHA-256 15dae88b6edacc5c51435d317e14e1e0bfb7729d46dddf2360bcfe4b8ee0b757) and its 35-member Soggfy-v3.0.0-rc.88-Windows-x64.zip (3,376,755 bytes; SHA-256 b36d039c6bb919b41c93e6d6258b89dd2c8c0fc6cb8593e23044c1e4af763db4). The audit passed outer and inner ZIP integrity, safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, exact-head parent and change scope, the embedded Classic M3U fix, and all 27 packaged source/text comparisons against the exact PR head. Relative to verified run 339, only README.md and MILESTONES.md changed in the package; release binaries are byte-identical. The reusable verifier and report are outputs/verify_run340_independent.py and outputs/Soggfy-run340-package-evidence.json; the Actions artifact remains downloadable from the linked workflow run.

This documentation-only CI pass does not add live acceptance evidence. The Classic Generate M3U save-dialog flow and exact-recording downloaded-track skip for one track identity have passed. Playback ownership and capture attribution through track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, and stalled-playback recovery remain open. PR #64 remains open and unmerged; the public RC88 prerelease has not been updated, and merge and official release remain separate gates.

## CI run 364, independent package verification, and live startup — December 5, 2026

PR #64 head `b1a054c1c790d22c52c33b242657ffc867f5c7ca` (parent `d303cde21ce18c378f85fe0f8ba0bbe9d73fae5e`) passed all four jobs in [GitHub Actions run #364](https://github.com/wefalltomorrow/Soggfy/actions/runs/47470939275): native regressions, both seeded 20,000-iteration sanitizer campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15911593265 (3,381,310 bytes; SHA-256 `f81da35271bd1efb284be36a3f449689abf0d829334b62091e65d11bc596c0ec`) and its 35-member `Soggfy-v3.0.0-rc.88-Windows-x64.zip` package (3,383,694 bytes; SHA-256 `b1fd43416773ae9d9bb155f2af15dcd57ac893dc822d50f131976c650dde7883`). ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic UI behavior, and exact head/parent/change scope passed. The reusable verifier and report are retained locally in `outputs/verify_run364_independent.py` and `outputs/Soggfy-run364-package-evidence.json`.

The run #364 DLL is installed at `C:\Users\Shimon\AppData\Roaming\Spotify\version.dll` (SHA-256 `27eb34a824441f93f37335475c1ae3e9ec572e9757764cebeaa9f89103bacf3e`), matching the packaged candidate, and read-only module inspection confirmed it loaded in all seven running Spotify processes. The previous DLL was preserved at `version.dll.soggfy-before-run364-20261205` (SHA-256 `56bfbbd05793b9b36c9c3cb8d5c1a60b94bf2cc497bde4c71f7ebf0db5fb9aeb`); the pre-existing `version.dll.soggfy-backup` remains unchanged.

Fresh post-restart `Soggfy.log` and `Soggfy-diagnostics.log` show initialization and exact metadata identity for Ticon — “Mirage” at position 2.165 seconds. Diagnostics through 2026-12-05 04:00:37 UTC report the player paused (`playing=0`, `eligible=0`), no decoder calls, no active capture, and zero callbacks in flight. Therefore this run verifies installation/startup and metadata identity only; no active-playback capture was exercised by this log window.

Previously accepted runtime checks remain the Classic Generate M3U save-dialog export (25 local entries), downloaded-track skip for one exact Spotify recording, and decoder smoke checks after a track change and restart. Still open are playback-instance ownership and complete attribution across track/ad/DJ/interstitial transitions; callback drain and synchronized shutdown across queued, running, cancellation, race, and failure paths; exact active-instance current-track skip; and end-to-end stalled-playback recovery. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending adequate ownership, provenance, completeness, preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official release remain separate gates.

## CI run 363 and independent package verification — December 5, 2026

The PR #64 head at run #363 was `d303cde21ce18c378f85fe0f8ba0bbe9d73fae5e` (parent `ee33fff40a394fc7ca731bb75098515ef990e812`) and passed all four jobs in [CI run 363](https://github.com/wefalltomorrow/Soggfy/actions/runs/47342138810): native regressions, both seeded 20,000-iteration sanitizer campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15845143650 (3,380,925 bytes; SHA-256 `ef454d2e4f66e3b0fac133f187844f5edbcc4bcdaace094c8bdea3bf7631508d`) and its 35-member `Soggfy-v3.0.0-rc.88-Windows-x64.zip` package (3,383,306 bytes; SHA-256 `5b211dbe868d4a5838a71e450a3b8b9d66ad8ca75a11981edc146a7aa12b643e`). ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, and all 27 packaged source/text files matching the exact head passed. Embedded Classic UI checks also passed. Evidence is retained in `outputs/verify_run363_independent.py` and `outputs/Soggfy-run363-package-evidence.json`.

This verifies CI and package provenance, not live Spotify acceptance. The installed DLL and latest supplied runtime logs are from run #353; run #363 has not yet been installed. Playback-instance ownership and capture attribution through track/ad/DJ/interstitial transitions, callback drain and synchronized shutdown, exact active-instance current-track skip, and stalled-playback recovery remain open. Previously accepted checks remain the Classic Generate M3U save-dialog flow, exact-recording downloaded-track skip for one identity, and decoder smoke checks after a track change and restart. Native podcast MP3 capture and saved-recording metadata refresh remain disabled pending adequate ownership and lifecycle evidence. PR #64 remains open and unmerged; merge and official release remain separate gates.

## CI run 370 and independent package verification — December 5, 2026

The exact PR #64 head 1f605e6ca681b56076ccdf142c8b010e9c771204 (parent 392de6027c6a97c4326e39c3961290d912343454) passed all four jobs in [GitHub Actions run #370](https://github.com/wefalltomorrow/Soggfy/actions/runs/47516445572): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15931244671 (3,383,560 bytes; SHA-256 d09d9389de3b58833f9d8f81592f44e5779f6d850cc787ea78fd945f29d55ab0) and its 35-member Soggfy-v3.0.0-rc.88-Windows-x64.zip package (3,386,104 bytes; SHA-256 324dd297e3f6b9b04944d15b37657f03ff87f9e03c58fa4ccdcbd548394c9287). ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic UI behavior, and exact head/parent/change scope passed. Evidence is retained in outputs/verify_run370_independent.py and outputs/Soggfy-run370-package-evidence.json.

Run #370 changes only README.md and MILESTONES.md relative to the code candidate from run #369. The packaged version.dll SHA-256 is edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16, matching the installed DLL. Read-only inspection confirmed that all seven running Spotify processes currently load that DLL from the Spotify folder, so the exact run #370 binary is already running.

The latest available diagnostics, through 2026-12-05 12:03:07 UTC, show playback paused at 2.512 seconds with no decoder calls, active/saved capture, or callbacks in flight. This verifies package provenance and that the candidate DLL is loaded; it does not establish fresh playback capture or publication. Playback-instance ownership and attribution across track/ad/DJ/interstitial transitions, callback completion and synchronized teardown across queued/running, cancellation, race, and failure paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery remain open. Previously accepted runtime checks remain the Classic Generate M3U save-dialog export, one exact-recording downloaded-track skip, and decoder smoke checks after track changes and restart. PR #64 remains open and unmerged; merge and official release remain separate gates.

## CI run 371, independent package verification, and current live diagnostics — December 5, 2026

The exact PR #64 head d996fde72acccda1de6f22777c04ffee72dddd0a (parent 1f605e6ca681b56076ccdf142c8b010e9c771204) passed all four jobs in [GitHub Actions run #371](https://github.com/wefalltomorrow/Soggfy/actions/runs/47520856668): native regressions, both seeded 20,000-iteration ASan/UBSan campaigns, and Windows regression/build/package checks.

Independent verification passed for Actions artifact 15932948688 (3,384,202 bytes; SHA-256 a1154dce4ca291b0abde5bbbb8b9332e19f72ee574acf80fef2338cc28e97527) and its 35-member Soggfy-v3.0.0-rc.88-Windows-x64.zip package (3,386,741 bytes; SHA-256 aa564a86fe10ef25317d1222371113adf873bae3895c1c744af966c1c42c550f). ZIP integrity and safe unique paths, all seven manifest hashes, validation-worker binding, AMD64 PE32+ metadata/imports, all 27 packaged source/text files against the exact head, embedded Classic UI behavior, and exact head/parent/change scope passed. Evidence is retained in outputs/verify_run371_independent.py and outputs/Soggfy-run371-package-evidence.json.

Run #371 changes only README.md and MILESTONES.md relative to run #370. The packaged version.dll SHA-256 is edbbeeba7b682b8c91f3e4243093db1dae27b48e32c562decfbfb25813358f16, matching the installed DLL. Read-only inspection confirmed that all seven running Spotify processes load that DLL from the Spotify folder.

The latest Soggfy-diagnostics.log entries, through 2026-12-05 13:15:05 UTC, identify Chicane — Saltwater at 2.512 seconds with playback paused (playing=0, eligible=0). The decoder probe reports no calls or callbacks in flight; capture status is zero for active, ready, and saved output. This confirms current initialization/identity monitoring but does not demonstrate a fresh capture or publication. Earlier logs include a rejected Mirage Ogg sequence gap and Ogg end-of-stream events without matching listen-completion/publication records.

Previously accepted runtime checks remain the Classic Generate M3U save-dialog export, downloaded-track skip for one exact Spotify recording, and decoder smoke checks after track changes and restart. Playback-instance ownership and capture attribution across track/ad/DJ/interstitial transitions, callback completion and synchronized teardown across queued/running, cancellation, race, and failure paths, exact active-instance current-track skip, and end-to-end stalled-playback recovery remain open. Native podcast MP3 publication and saved-recording metadata refresh remain disabled pending adequate ownership, provenance, completeness, preservation, and lifecycle evidence. PR #64 remains open and unmerged; merge and official release remain separate gates.
