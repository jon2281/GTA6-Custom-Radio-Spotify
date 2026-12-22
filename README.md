![Vice Air Radio — in-car audio and phone player](docs/vice-air.svg)

Play Spotify desktop or YouTube Music through your car speakers. Keep the music beside a parked car, lower it for conversations and let a local DJ take the mic between tracks.

[**Downloads**](#downloads) · [**R5.1b first drive**](R5.1b.md) · [**Phone walkthrough**](docs/README.md) · [**DJ and news**](#dj-and-news) · [**Roadmap**](docs/ROADMAP.md)

## Downloads

### R5.1b · Custom Radio 2.0.0 · Windows x64

[**Install or upgrade**](R5.1b.md#install-or-upgrade) · [Test results](R5.1b.md#test-results) · [Release notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r5.1b) · [Checksum](R5.1b-SHA256SUMS.txt) · [Source patch](Custom-Radio-v2.0.0-to-Vice-Air-R5.1b.patch.txt)

**Tested in-game with Spotify desktop and YouTube Music.** We heard smooth playback and track changes on our test PC. R5.1b moves YouTube Music volume checks off the audio thread and improves buffering before and after ignition. The phone, local mixes, DJ, news and parked-car fade are included.

| Download | What to choose | Downloads |
| --- | --- | --- |
| [**R5.1b**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5.1b/Vice-Air-R5.1b-Windows-x64.zip) | Main installer. Upgrade directly from public R5 Preview 1 or stock 2.0.0. Public R4 / P4 also need the original 2.0.0 ASI. | ![R5.1b downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r5.1b/Vice-Air-R5.1b-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=ff71a4) |
| [**Vice Air News**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5-preview1/Vice-Air-News-R5.zip) | Optional station with 30 fictional reports from News Desk. Enable Multiple stations. | ![News station downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r5-preview1/Vice-Air-News-R5.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=51f6e3) |

[**Try the first drive →**](R5.1b.md#drive-1--one-station) · [Phone controls](docs/README.md) · [Optional audio](docs/README.md#optional-audio) · [Build instructions](R5.1b-BUILD.txt)

### After Hours · R5.2 Preview 1 · Untested in-game

[**Preview guide and rollback**](R5.2-preview1.md) · [Release notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r5.2-preview1) · [Checksums](R5.2-preview1-SHA256SUMS.txt) · [Source](Custom-Radio-v2.0.0-to-Vice-Air-R5.2-preview1.patch.txt)

The Studio hosts have 110 new lines and 12 new returns from the news. The reporter has 60 new local updates. The DJ remembers which clips played across restarts. Expect adult language and fictional sponsors.

| Optional download | What to choose | Downloads |
| --- | --- | --- |
| [**After Hours**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5.2-preview1/Vice-Air-R5.2-preview1-Windows-x64.zip) | Install public R5.1b first. Choose Studio Male or Studio Female for the new host scripts. | ![After Hours downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r5.2-preview1/Vice-Air-R5.2-preview1-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=ff71a4) |
| [**The Fennec**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5.2-preview1/Vice-Air-Fennec-Original.zip) | 100 original links and 40 returns by [MathGus Radio](https://mathgus.github.io/), [shared with permission](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80#issuecomment-7930044245). Already installed? Keep your copy. | ![Fennec downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r5.2-preview1/Vice-Air-Fennec-Original.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=51f6e3) |

### Previous downloads · R5 Preview 1, R4 and Phone P4

| Earlier build | What to choose | Downloads |
| --- | --- | --- |
| [**R5 Preview 1**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5-preview1/Vice-Air-R5-preview1-Windows-x64.zip) | Previous playtest. [Preview guide](R5.md) · [Release notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r5-preview1) | ![R5 downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r5-preview1/Vice-Air-R5-preview1-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=ff71a4) |

**Windows x64 · Community preview** for [kunaiss’s Custom Radio 1.9.2](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/releases/tag/v1.9.2). Install R4 first. Phone P4 includes selected fixes from 1.9.3 and development builds, but its installer still checks for the exact public R4 plugin. If you already use another base version, keep your working installation backed up.

| Installer or pack | What to choose | Downloads |
| --- | --- | --- |
| [**R4 radio**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r4/Custom-Radio-R4-Preview-1.9.2-Windows-x64.zip) | Install first over official **1.9.2** | ![R4 radio ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r4/Custom-Radio-R4-Preview-1.9.2-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=51f6e3) |
| [**Phone P4**](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-Radio-Phone-P4-Windows-x64.zip) | Optional phone, local library and audio fixes. Requires R4. | ![Phone P4 ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/phone-p4/Vice-Air-Radio-Phone-P4-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=ff71a4) |
| [**News Desk**](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-News-Desk-P4.zip) | Optional 46 extra recordings. Requires P4. | ![News Desk ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/phone-p4/Vice-Air-News-Desk-P4.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=ffb568) |
| [**Fennec importer**](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-Fennec-Importer-P4.zip) | Optional local converter for an existing MathGus pack. R4 or P4. | ![Fennec importer ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/phone-p4/Vice-Air-Fennec-Importer-P4.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=51f6e3) |

[Phone P4 release notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/phone-p4) · [P4 checksums](docs/P4-SHA256SUMS.txt) · [P4 source and tests](p4/README.md) · [R4 notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/r4) · [R4 checksum](R4-SHA256SUMS.txt)

<details>
<summary>Earlier downloads and restore order</summary>

| Earlier release | Compatibility | Downloads |
| --- | --- | --- |
| [**Phone P1**](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p1/Vice-Air-Radio-Phone-P1-Windows-x64.zip) | Earlier phone preview for R4. Use only one phone build. | ![Phone P1 ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/phone-p1/Vice-Air-Radio-Phone-P1-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=a4b5d0) |
| [**Preview r3e**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r3e/Spotify-Preview3-r3e-1.9.2-Windows-x64.zip) | Earlier standalone preview for 1.9.2. Restore before R4. | ![Preview r3e ZIP downloads](https://img.shields.io/github/downloads/jon2281/Vice-Air-Radio/r3e/Spotify-Preview3-r3e-1.9.2-Windows-x64.zip?label=downloads&displayAssetName=false&labelColor=132438&cacheSeconds=300&color=a4b5d0) |

Close the game and runner. To move from Phone P1 to P4, run P1 Setup again to restore R4. Then install P4. To go back to stock from P4, restore R4 with P4 Setup first, then restore Custom Radio with R4 Setup. For r3e use its own Restore option. Keep your original backups.

[Phone P1 notes](https://github.com/jon2281/Vice-Air-Radio/releases/tag/phone-p1) · [P1 patch](R4-to-Phone-P1.patch.txt) · [r3e guide](README-r3e.md)

</details>

The counters track ZIP downloads on GitHub and can take time to refresh. They don’t count unique players or successful installs. Choose the named ZIPs above. GitHub’s automatic source archives don’t include the installers.

## First drive

*Earlier R4 and Phone P4 instructions. For Custom Radio 2.0.0 see the [R5.1b guide](R5.1b.md).*

1. **Back up.** Close the game and runner. Save a copy of your plugins and settings. Start from official Custom Radio 1.9.2 on standalone VISE. Restore any earlier Vice Air preview first.
2. **Install R4.** Extract the entire R4 ZIP. Read `START HERE.txt`, open **Custom Radio R4 Setup.exe** and select `plugins\gta6-custom-radio.asi`. The unsigned installer verifies the base, creates backups and preserves your existing `radio.ini`. Keep the extracted folder for Restore.
3. **Prepare one player.** Start a song, pause it and leave the player open. For Spotify use the Windows desktop app. For YouTube Music use **YouTube Music - Radio R4**, which opens Google’s site in a dedicated Chrome profile. Ordinary tabs won’t connect. You can also launch `plugins\gta6-custom-radio\dj-r4\RadioWeb.exe`. Pause the unused player if both are open.
4. **Pick the same service in the game.** Open **Pause → Custom Radio → Playback → Player controls → Music player**. A fresh R4 setup starts with YouTube Music. If the source is missing, check **Sources → Spotify / YouTube Music**.
5. **Listen through the car.** Use Wheel mode, enable **Use game audio** and restart when prompted. Tune the powered car radio to **Custom**. Switch to a regular station, then back to Custom. You should hear one source at a time.

## The phone in P4

| Now Playing | Saved on PC | Song and artist search |
| :---: | :---: | :---: |
| [![Sunset player and local heart](docs/local.png)](docs/local.png) | [![Saved list and three local mixes](docs/saved.png)](docs/saved.png) | [![Controller search keyboard](docs/search.png)](docs/search.png) |

*P4 renderer previews with sample tracks. Select any screen to enlarge it.*

Open Vice Air and press **D-pad Right** to save the song locally. Press **Up → Saved on PC → Y** to search. The heart keeps a bookmark on this computer. It does not change your Spotify or YouTube Music account. Replay works only when the selected player still has a matching track loaded and accepts the request.

**[Follow the illustrated phone guide →](docs/README.md)** · [See test results and open questions](docs/ROADMAP.md)

## Radio wheel and pause menu

On Custom, hold **D-pad Left** with the Auto, Xbox or DualSense preset. Release X or Square **before closing the wheel**. The phone and the wheel use different shortcuts.

| Action | Xbox | PlayStation | Keyboard |
| --- | --- | --- | --- |
| Next song | Tap X or Menu | Tap Square or Options | = |
| Previous song | Hold X for 0.8 s or tap View | Hold Square for 0.8 s or tap Create | - |
| Play or pause | Hold RS for 2 s | Hold R3 for 2 s | P |
| Next source | Hold Menu for 4 s | Hold Options for 4 s | . |
| Previous source | Hold View for 4 s | Hold Create for 4 s | , |

For repeat, choose **Playback → Player controls → Toggle repeat**, then resume. Select it twice before resuming to cancel. The Custom preset uses your own bindings. Some media controls depend on what the selected app or song supports.

## After you park

![Parked playback example. Leave the car once. Music fades with distance and stops by 25 metres or 60 seconds, whichever comes first.](docs/car-audio.svg)

Under **Playback → Car playback**, choose the behavior you want.

| Goal | Settings |
| --- | --- |
| Follow the car’s own radio | Turn **Follow car radio power** on with **Use game audio** enabled. |
| Keep playing while seated and stop on exit | Turn **Follow car radio power** and **Keep music near parked car** off. |
| Leave music beside the car on one tap | Turn **Follow** off and **Keep music near parked car** on. Turn **Require two taps to keep music** off. Try **25 m** for range and **60 s** for the timer. |

The illustration shows one example. Existing settings are preserved. A timer of zero disables the timer. Distance can still end playback. If the timer is missing, check that outside playback is enabled.

For quieter music while people talk, open **Playback → Speech fades**. The numbers are the percentage of music you still hear. At 25%, one quarter remains. Calls and cutscenes have their own levels. Nearby voices can sometimes trigger a fade.

## DJ and news

[After Hours](R5.2-preview1.md) expands the Studio catalog below. The original counts apply to R5.1b and earlier.

> “Vice City has two seasons. Boat show, and boat in your living room.”
> — Vice Air studio host

Open **Playback → DJ & news**. Choose a voice, adjust its volume and spacing, and toggle local reports or spoken song names. The DJ waits for suitable track changes and can stay quiet during calls and dialogue.

| On air | What you hear |
| --- | --- |
| R4 studio | Two studio voices share 80 original lines. Each has eight returns from the news. Spoken song IDs use an installed Windows voice when a usable title is available. |
| Local reporter | 30 reports respond to time, weather, broad area and police attention. The reporter cannot identify your exact crime or mission. |
| News Desk for P4 | 30 alternate reports and eight new returns per studio voice. Install the bank beside the phone icon. |
| Fennec | Use the optional original pack above or import compatible MathGus recordings. Without a compatible pack, the host falls back to Studio male. |

[**Set up optional voices, news and game bulletins →**](docs/README.md#optional-audio)

## Feedback and source

[Report a bug](https://github.com/jon2281/Vice-Air-Radio/issues/new) with your build, runner, VISE version, player, controls, steps and what you heard. Leave out personal paths, account details, full logs, saved playlists and browser profiles.

## Source and credits

Apply [the R4 patch](Custom-Radio-R4-v1.9.2.patch.txt) to the upstream v1.9.2 commit `1611dcc`. The ZIP includes [installer](R4-Setup.cs) and [launcher](RadioWeb.cs) source. [ZIP checksum](R4-SHA256SUMS.txt) · [Host scripts](R4-host-lines.json) · [Local reports](R4-local-lines.json) · [Source notes](R4-SOURCE.txt) · [Earlier preview documentation](README-r3e.md)

Thanks to kunaiss and the Custom Radio contributors, VISE, and MathGus for [the Linux host concept](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80). Studio clips use [Kokoro-82M](https://huggingface.co/hexgrad/Kokoro-82M) and [kokoro-onnx](https://github.com/thewh1teagle/kokoro-onnx). Developed with assistance from OpenAI Codex. The game, music, web profiles and private Discord integration are excluded.

The [P4 installer ZIP](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-Radio-Phone-P4-Windows-x64.zip) includes its source, changes from R4, build instructions and notices. The phone draws on [FruityMusic](https://github.com/hadobedo/FruityMusic) and adapts the [phone-kit](https://github.com/dazacode/phone-kit) approach under MIT, with thanks to vise-trailer and Palmshift.

Vice Air’s modified radio code is [GPL-3.0-or-later](LICENSE), following the [upstream license](https://github.com/kunaiss/GTA-6-Custom-Radio-Station#license). Keep the credits and corresponding source with redistributed code. Third-party components keep their licenses. Game content and third-party voice recordings are outside this grant.
