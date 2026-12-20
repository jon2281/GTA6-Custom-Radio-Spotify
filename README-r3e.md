# Spotify for GTA6 Custom Radio

[![r3e ZIP downloads](https://img.shields.io/github/downloads/jon2281/GTA6-Custom-Radio-Spotify/r3e/Spotify-Preview3-r3e-1.9.2-Windows-x64.zip?label=r3e%20ZIP%20downloads&displayAssetName=false&color=16835b&logo=github)](https://api.github.com/repos/jon2281/GTA6-Custom-Radio-Spotify/releases/tags/r3e)

**[Download the Windows x64 installer ZIP](https://github.com/jon2281/GTA6-Custom-Radio-Spotify/releases/download/r3e/Spotify-Preview3-r3e-1.9.2-Windows-x64.zip)** · [Release notes](https://github.com/jon2281/GTA6-Custom-Radio-Spotify/releases/tag/r3e) · [Source patch](https://github.com/jon2281/GTA6-Custom-Radio-Spotify/releases/download/r3e/Spotify-Preview3-r3e-v1.9.2.patch.txt)

Preview 3 r3e is an unofficial add-on for [kunaiss’s Custom Radio v1.9.2](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/releases/tag/v1.9.2) on standalone VISE. It lets Spotify desktop play through the game’s car speakers. Choose when the music stops, set how quickly it fades with distance and lower it during dialogue, calls or cutscenes.

## Install or upgrade

1. Close the game and runner. Back up `radio.ini`. **Upgrading from r2 or another preview?** Use that version’s Setup to restore the official v1.9.2 plugin first. Older downloads are in [the original discussion](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/issues/105).
2. Keep the official data folder and both station indexes. Extract the entire **installer ZIP** above and read `START HERE.txt`. GitHub’s automatic source archives do not contain the installer.
3. Open `Spotify Preview 3 Setup.exe`, select the installed `plugins\gta6-custom-radio.asi` and choose **Install**. The checked preset turns on game audio and **Follow car radio power**. Uncheck it to preserve existing settings.
4. Start a song in Spotify desktop, launch the game, tune a powered vehicle radio to **Custom** and select **Spotify**.

The unsigned installer works offline, checks the original plugin and backs up both files. To undo the update, close the game and runner and use **Restore** in r3e Setup. Restoring your old settings is optional.

## Choose how music behaves

In **Custom Radio Settings → Playback → Spotify in cars**, change the switches and timer without restarting.

| When the engine shuts off | Follow car radio power | Keep Spotify near parked car | Parked radio timer |
| --- | --- | --- | --- |
| Follow the powered Custom station (preset default) | On | Ignored | Ignored |
| Keep playing until you leave the seat | Off | Off | Ignored |
| Fade as you walk away | Off | On | Off |
| Fade with distance and stop after a minute | Off | On | 60 seconds |

The timer starts when you exit and pauses with the game or radio. Select it to enter 1–3,600 seconds. Getting back in cancels it. Walking beyond the configured range stops playback sooner.

For Direct playback through Windows, turn **Follow car radio power** off first. Then turn **Use game audio** off in Playback and restart. Turn game audio back on and restart before using Follow again.

## Test results and next steps

**December 19, 2026 · Preview 3 r3e**  
The installer and plugin are unchanged. If you already have r3e, you can keep using it.

### In-game listening tests

We used Spotify desktop with game audio on Windows, Vodka 0.8.1 and VISE 0.7.1. The local test build uses the same radio code as public r3e and adds a private Discord integration. The release ZIP contains the radio preview only.

| Test | What happened |
| --- | --- |
| Pause and resume | One song played. The return sounded smooth, and the game resumed reading 48 kHz stereo audio. |
| Change stations with Follow on | Spotify stopped on a regular station and came back on Custom. We heard no overlap. |
| Exit and get back in with Follow on | Spotify stopped when radio power went off and resumed when the car radio powered up again. |
| Parked playback with Follow off | About 1.8 m from the car, playback stopped after 60 seconds and the buffer closed. A second session also logged a full 60-second countdown and stop. |

These results cover the transitions above. A later unexpected game exit in the first session remains unexplained. The available logs do not establish a link to the radio. Long-session stability still needs testing.

### Public build verification

The published patch applied to a clean v1.9.2 checkout at `1611dcc`. All **12 unit checks, 8 integration checks and the VISE compatibility check** passed. On an isolated copy, both installer options produced the expected plugin. Restore returned the original plugin and settings byte for byte.

The new [parking checks](parking_checks.cpp) passed with the timer off and with every duration from 1 to 3,600 seconds. They simulate a five-second pause during the final fade, expiry and re-entry. They also check native and Direct volume curves in 1 cm steps for every whole-meter range from 5 to 100 m. Listening tests are still needed to catch audible skips.

To repeat those checks, [apply the r3e patch](SOURCE.txt), copy `parking_checks.cpp` to the root of that checkout and run these commands in a Visual Studio 2022 Developer Command Prompt.

```bat
cl /nologo /std:c++20 /EHsc /O2 /I.\src parking_checks.cpp /Fe:parking_checks.exe
parking_checks.exe
```

### Next tests

1. **Long drives.** Listen for skips or sudden volume changes when leaving the car and quickly getting back in. Compare Follow on and off. If the game exits, note the last action and exact time.
2. **Direct playback.** Repeat pause, station and exit tests after restarting with Follow and game audio off. Compare the results with native audio.
3. **Dialogue.** Check that calls and direct replies lower music while unrelated street conversations leave it alone.

## Known limitations and feedback

Parked playback is experimental. There can still be a brief skip or volume change on exit. Conversation detection can pick up nearby speech. Temporary station muting may affect other media. Connected call detection requires VISE 0.7 or newer.

Please [report issues with this preview here](https://github.com/jon2281/GTA6-Custom-Radio-Spotify/issues). Include your radio settings, what you expected to hear, and whether you were starting, entering or leaving a car. Omit account details and private paths. [Upstream discussion #105](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/issues/105) has the original proposal and earlier previews.

## Source and verification

The [patch](Spotify-Preview3-r3e-v1.9.2.patch.txt) contains the code changes and tests against [upstream commit 1611dcc](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/1611dcc19b1865d064e83963eb59d6f5effb78c9). See [build instructions and credits](SOURCE.txt), [installer source](Setup.cs), [preset](Preset.txt) and [release checksums](SHA256SUMS.txt). The installer expects its binary delta from the release ZIP. This repository contains no game files or personal saves.

Thanks to kunaiss and contributors, mastersword64, letilav0 and the radio-native contributors. This community preview was developed with help from Codex. See the [radio-native](LICENSE-NativeUI.txt), [MinHook](LICENSE-MinHook.txt) and [VISE](LICENSE-VISE.txt) notices.

The badge counts downloads of the r3e installer ZIP from this repository. It can lag behind [GitHub’s release data](https://api.github.com/repos/jon2281/GTA6-Custom-Radio-Spotify/releases/tags/r3e). Repeat downloads count. Earlier issue attachments are outside this total.
