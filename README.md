<img src="vice-air.png" width="88" height="88" alt="Vice Air Radio vinyl icon" align="right">

# Vice Air Radio · R4 preview

An unofficial Windows x64 add-on for [Custom Radio 1.9.2](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/releases/tag/v1.9.2). Listen through a car’s speakers, switch between Spotify desktop and YouTube Music, and choose how much of the show you want to hear.

[**Download the R4 installer ZIP**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r4/Custom-Radio-R4-Preview-1.9.2-Windows-x64.zip) · [Release notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r4) · [R4 source patch](Custom-Radio-R4-v1.9.2.patch.txt) · [Older r3e release](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r3e)

![R4 ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r4/Custom-Radio-R4-Preview-1.9.2-Windows-x64.zip?label=R4%20ZIP%20downloads)

## Getting started

1. Close the game and runner. Back up your settings. Start with official Custom Radio **1.9.2** on standalone VISE. If you use an earlier preview, use its own installer to restore the official plugin first.
2. Extract the full R4 installer ZIP. Read **START HERE.txt**, run **Custom Radio R4 Setup.exe**, and choose the installed `plugins\gta6-custom-radio.asi`. The unsigned installer verifies the base file, backs up the plugin and settings, and keeps your existing radio.ini. Keep the entire extracted folder for Restore.
3. For **YouTube Music**, use the optional **YouTube Music - Radio R4** shortcut or open `plugins\gta6-custom-radio\dj-r4\RadioWeb.exe`. It opens [Google’s music site](https://music.youtube.com/) in a dedicated Chrome profile. Play a song, then pause it to establish the media session. Reserve that profile for music. Keep other browsers open if you like. Ordinary tabs in Chrome, Edge or Firefox won’t connect to this player. YouTube playlist links are a separate source.
4. For **Spotify**, open the Windows desktop app. Start a song and pause it. You can keep both players open. Pause the unused player to avoid hearing it separately.
5. Open **Pause → Custom Radio → Playback → Player controls → Music player** and select your player. The initial R4 choice is YouTube Music. Tune a powered car radio to **Custom**, enable **Use game audio**, and restart if the game requests it. The choice is saved. Try switching players while parked.

## Optional Vice Air phone app · Preview 1

[Download the phone add-on for Windows x64](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p1/Vice-Air-Radio-Phone-P1-Windows-x64.zip) · [Test notes and checksum](https://github.com/jon2281/Vice-Air-Radio/releases/tag/phone-p1) · [Incremental source patch](R4-to-Phone-P1.patch.txt)

This experimental add-on requires **the public R4 build above**. It targets Windows, standalone VISE 0.7.1 with the overlay enabled, and game build 1.0.2.1. Install R4 first, close the game and runner, extract the phone ZIP and open **Vice Air Phone Setup.exe**. Select the installed `plugins\gta6-custom-radio.asi`. Run the same unsigned installer again to restore R4. Keep your settings backed up.

1. Play and pause a song in Spotify desktop and in **YouTube Music - Radio R4**. Sign in through the players themselves. The phone uses their Windows media sessions. Browse your library and playlists in the desktop apps.
2. Open the in-game phone, choose the neon **Vice Air** tile and release the button. The screen shows the selected player, title, artist and progress when available. Phone controls apply only while the tile is open.
3. On foot, press Play to try listening without the in-game headphones. Entering a vehicle ends portable playback. Tune a powered radio to **Custom** for car speakers. Switching players updates the same setting used in the pause menu.

| Phone action | Xbox | PlayStation | Keyboard |
| --- | --- | --- | --- |
| Play or pause | A | Cross | K |
| Previous / next | LB / RB | L1 / R1 | J / L |
| Switch player | X | Square | I |
| Back | B | Circle | Backspace |

These controls are separate from the radio wheel below. **Previous** may restart the song, depending on the player. The phone includes an original Windows interface inspired by [FruityMusic](https://github.com/hadobedo/FruityMusic). It uses the existing radio audio engine.

**Test status** · Both builds passed the eight radio integration checks and the VISE compatibility check. Simulated phone tests covered opening, held buttons, switching, calls, focus loss and three display sizes. The installer passed two install/restore cycles and rejected an altered patch. Live phone controls, player switching and the transition from walking to driving still need confirmation. Please [share feedback](https://github.com/jon2281/Vice-Air-Radio/issues) without private paths, account information or song history.

## Radio wheel and pause menu

Under **Playback → Player controls**, queue play/pause, previous or next track, or previous or next source. Actions take effect after you leave the pause menu. The hints follow your control preset. With **Auto**, **Xbox** or **DualSense**, hold **D-pad Left** to open the wheel on Custom. Release X or Square while the wheel is still open. The on-screen prompts show a tap for next and a hold for previous. Neither stick changes songs. Auto also supports the keyboard.

| Action | Xbox | PlayStation | Keyboard |
| --- | --- | --- | --- |
| Next song | Tap X or Menu | Tap Square or Options | = |
| Previous song | Hold X for 0.8 s or tap View | Hold Square for 0.8 s or tap Create | - |
| Play or pause | Hold RS for 2 s | Hold R3 for 2 s | P |
| Next source | Hold Menu for 4 s | Hold Options for 4 s | . |
| Previous source | Hold View for 4 s | Hold Create for 4 s | , |

For repeat, choose **Playback → Player controls → Toggle repeat**, then resume. Select it twice before resuming to cancel. The Custom preset uses your own bindings. Some media controls depend on what the selected app or song supports.

## DJ & news

Open **Playback → DJ & news** to turn the host on or off, pick a studio voice, adjust voice volume and spacing, or switch local reports and spoken song IDs on or off.

- The two studio voices share 80 original lines, including listener dedications, station breaks, jokes and reactions. The host leaves gaps between appearances. A quiet track change can be intentional. New lines wait for a track change and avoid calls or dialogue when detected.
- A separate local reporter has 30 short clips. Time, weather, coarse regions and changes in police attention help pick a suitable report. Reports are game-inspired commentary. They cannot identify a particular crime or replay your mission history. Local updates default to a minimum of three minutes apart.
- Spoken song introductions use a locally installed Windows speech voice and short current-track metadata. Missing, long or unsuitable names can be skipped. The host announces the current song only.
- Studio voices use prerecorded local synthesis. Free space is needed for 206 audio clips, including 16 reserved returns from the news. The experimental game bulletin search and the original Fennec recordings are excluded from the public preview. Selecting Fennec without an existing compatible pack falls back to Studio male.

## Car audio

**Car playback** controls the parked timer, outside range, door attenuation and following vehicle power. Turn Follow off to keep music near the parked car. Turn off Require two taps for single-tap exits. **Speech fades** controls how much music remains during conversations, calls and cutscenes. Dialogue detection can pick up nearby voices.

## Checks and feedback

The public Windows build passed 11 CTest cases, eight isolated integration checks, catalog validation for 135 settings, and a VISE compatibility check. The installer reproduced the plugin and 206 clips in an isolated folder and restored twice. An earlier local R4 build fed YouTube Music into the game at 48 kHz stereo and triggered a local report. Switching between two open players, the new X button timing and commentary still need in-game feedback. An earlier private preview demonstrated 48 kHz stereo playback, parked fade, dialogue ducking and DJ clips in-game.

Please [open an issue](https://github.com/jon2281/Vice-Air-Radio/issues) with your runner, VISE version, player, input preset, steps and what you heard. Remove personal paths and account information from excerpts. Never share browser profiles, passwords or session files.

## Source and credits

Apply [the R4 patch](Custom-Radio-R4-v1.9.2.patch.txt) to the upstream v1.9.2 commit `1611dcc`. The ZIP includes [installer](R4-Setup.cs) and [launcher](RadioWeb.cs) source. [ZIP checksum](R4-SHA256SUMS.txt) · [Host scripts](R4-host-lines.json) · [Local reports](R4-local-lines.json) · [Source notes](R4-SOURCE.txt) · [Earlier preview documentation](README-r3e.md)

Thanks to kunaiss and the Custom Radio contributors, VISE, and MathGus for [the Linux host concept](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80). Studio clips use [Kokoro-82M](https://huggingface.co/hexgrad/Kokoro-82M) and [kokoro-onnx](https://github.com/thewh1teagle/kokoro-onnx). Developed with assistance from OpenAI Codex. The game, music, web profiles and private Discord integration are excluded.
