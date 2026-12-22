# Development and testing

[Radio guide](../README.md) · [Phone walkthrough](README.md) · [Development thread](https://github.com/jon2281/Vice-Air-Radio/issues/1)

## R5.2 Preview 1 · Untested in-game

[After Hours setup and listening test](../R5.2-preview1.md) · [Share feedback](https://github.com/jon2281/Vice-Air-Radio/issues/1)

- **Available now** — 110 new Studio links, 12 new returns per host, 60 local reads and rotation history across restarts. The original Fennec pack is an optional separate download with [MathGus](https://mathgus.github.io/) credited.
- **Offline checks passed** — both Studio voices, saved rotation, reaction cooldowns, damaged history, news cues, upgrade and restore. A pack detection issue found in testing was fixed before publishing.
- **Next listening pass** — compare voice and music levels, listen for repeats after reloading, check timing after news and report any words clipped by the next track. Spotify and YouTube Music results below apply to R5.1b.
- **Exploring** — additional opt-in voice scripts and offline line packs. Live headline feeds and live generation are outside this preview.

## R5.1b · Released

[Download R5.1b](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r5.1b) · [Upgrade guide](../R5.1b.md) · [Test results](../R5.1b.md#test-results)

The Windows build now uses Custom Radio 2.0.0. We tested playback and track changes in-game with Spotify desktop and YouTube Music. The dedicated YouTube Music window uses a background mixer check. Both players benefit from changes to buffering and sample-rate handling.

### What to test next

- Drive for at least ten minutes with each player. Note any skip and the approximate time.
- Try a news break, pause and resume, then park and return to the car.
- Switch players with both open. Check the phone title, artwork and playback controls.
- Compare speaker and headphone output. If Spotify skips, check whether long mixer scans coincide with the skip before changing its capture path.

[Share results in the development thread](https://github.com/jon2281/Vice-Air-Radio/issues/1). Remove personal paths, account information and song history from log excerpts.

## Earlier Phone P4 results

Phone P4 is a Windows test preview built on public R4. It brings the player onto the handset, adds two themes and introduces a local music library with three mixes. It also incorporates [Custom Radio 1.9.3’s display and menu fixes](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/releases/tag/v1.9.3), [audio rate detection](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/commit/68383e0c2f44c213903d9bf12103cc73e0c24136) and [a short grace period for radio reentry](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/commit/ecb8f6b3ea7ed3cc26496622b1622bff402064d9). The last two came from development work. Vice Air limits the grace period to the same car and resets its rate estimate when the source process changes.

## What we verified

| Area | Evidence |
| --- | --- |
| Earlier P3b in-game test | On-foot reopen, switching to Spotify, artwork and single-track skip worked. P4 adds controls that still need live feedback. |
| P4 Windows build | Eight offline integration checks and the VISE compatibility check passed. The public installer reproduced the target, restored twice, preserved test settings and lists, and rejected a damaged delta. |
| Phone and music | Offline tests covered drawing, theme persistence, input, search, mixes, HTML export and simulated Shuffle responses. |
| Optional audio | Verified all 46 extra News Desk recordings. The local Fennec importer converted 140 recordings and refused an existing output folder. |

## What to test now

1. **On foot** — Start playback, switch windows, return, close the phone and reopen it. Check the artwork and skip once. Tell us if you see a blank screen or need a second press.
2. **In a car** — Try the same car after a long drive, then a different one. Listen for overlapping stations, an exit skip or a volume jump. Compare following radio power with a 60-second parked fade.
3. **During a call** — Check that the phone gives way, dialogue is audible and the music returns smoothly. Note whether unrelated nearby chatter lowers it.
4. **In the library** — Save a track, search by artist, add it to a mix, restart and check the result. Compare Replay and Shuffle with what the desktop app actually does.
5. **On air** — Check which host you hear, how soon reports repeat and whether optional game bulletins briefly interrupt the music.

## Next priorities

- Investigate missed first inputs, phone reopening after calls and long-drive audio glitches using reproducible reports.
- Compare player support for Shuffle, seeking and switching. Improve prompts when a player declines a request.
- Review remaining upstream mixer recovery changes and test newer VISE versions before recommending them.
- Improve news selection and reduce repeated lines. Keep spoken reports and extra recordings optional.

**Research only.** Account Likes, full catalog search and automatic playback of a saved mix would need reliable track identifiers, supported access and user authorization. These are open questions, with no promised release date.

[Report a problem](https://github.com/jon2281/Vice-Air-Radio/issues/new) with your build, VISE version, input device, player, the shortest steps to reproduce it and what you expected. Remove account details, paths, song history and unrelated logs.
