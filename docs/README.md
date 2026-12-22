[← Vice Air Radio](../README.md) · [Downloads](../README.md#downloads) · [Roadmap and fixes](ROADMAP.md)

![Vice Air Radio](vice-air.svg)

# Vice Air phone walkthrough

**[R5.1b installer and first drive](../R5.1b.md)** · [Test results](../R5.1b.md#test-results)

R5.1b includes the phone. Skip the separate P4 installer if you use R5.1b. The examples below show the shared controls with the P4 artwork.

Try this while parked. Allow a few seconds for the active music player to report its title and artwork. The screens below come from P4’s actual renderer with sample metadata. The record sleeve is Vice Air’s fallback when the player has no cover art.

## Install the phone

1. Follow [First drive](../README.md#first-drive) to install **public R4**. If you already use Phone P1, run its own installer again to restore R4. You can skip P1 entirely on a fresh install.
2. Close the runner and game. Back up the plugins folder. Extract [Phone P4](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-Radio-Phone-P4-Windows-x64.zip) completely. Keep the files together. [Verify the ZIP](P4-SHA256SUMS.txt) before installing.
3. Run **Vice Air Phone Setup.exe** and select `plugins\gta6-custom-radio.asi`. Setup is unsigned. It checks the R4 file, saves a backup and adds the phone icon to `scripts\vice-air`. Selecting the installed P4 file in the same installer restores R4.
4. Play and pause a song in Spotify desktop or **YouTube Music - Radio R4**. Leave the app open. Launch the game and select the **Vice Air** record icon on the in-game phone. Release the selection button before using playback controls.

Our test target is Windows x64 with standalone VISE 0.7.1, overlay enabled, and game build 1.0.2.1. Other combinations need live testing.

## 1 · Play a song

| Sunset | White | Player controls |
| :---: | :---: | :---: |
| [![Sunset player with a filled local heart](local.png)](local.png) | [![Light player with transport controls](xbox.png)](xbox.png) | [![Choose the music player and playback settings](menu.png)](menu.png) |

Press **Down** on Now Playing to change themes. Press **Up** for Controls. Use Up and Down to move, A to choose and B to return. On foot, press Play to try portable audio. In a car, select **Custom** with radio power on.

| Now Playing | Xbox | PlayStation | Keyboard |
| --- | --- | --- | --- |
| Play or pause | A | Cross | K or Enter |
| Previous / next | LB / RB | L1 / R1 | J / L |
| Switch player | X | Square | I |
| Controls | D-pad Up | D-pad Up | Up or M |
| Theme | D-pad Down | D-pad Down | Down or T |
| Save or unsave on this PC | D-pad Right | D-pad Right | Right or H |
| Back | B | Circle | Backspace or R |

**Switching players** works best after both players have played a song. The header shows which service is selected. If you see *Use player* beside Shuffle, set it in the music app. Vice Air only shows On or Off when it can read and change that player’s setting. Repeat uses your Custom Radio repeat count. [See the light Controls screen](menu-white.png).

## 2 · Save, search and make a mix

| Save the current song | Find it later | Type with the controller |
| :---: | :---: | :---: |
| [![Heart and Saved on PC label](local.png)](local.png) | [![Saved songs listed with their players and artists](saved.png)](saved.png) | [![Search by song or artist on a six-column keyboard](search.png)](search.png) |

1. **Save.** While a title is visible on Now Playing, press D-pad Right. A pink heart means the song is saved on this PC. Pressing Right again there unsaves it.
2. **Browse.** Open **Controls → Saved on PC**. Move with Up and Down. LB and RB cycle through favorites and three separate mixes.
3. **Search.** Press Y or Triangle. Move on the grid with the D-pad, enter a character with A or Cross and erase with X or Square. Press Y or Triangle again to show results. B cancels the edit. On keyboard use U to open or finish, the arrows to move, K to type and I to erase. Search checks song and artist names in the current list.
4. **Build a mix.** In Saved on PC, highlight a song. Press Left to choose Mix 1, 2 or 3, then X or Square to add it. Use LB or RB to see that mix. Inside a list, Right asks before removing an entry. A confirms and B cancels. Removing from one list leaves the others alone.
5. **Replay.** A Replay prompt appears only when the selected player already has a matching track loaded. Some players reject seeking. Vice Air compares the service, title and artist, so two recordings with identical metadata may match.

**Want a different song?** Choose **Controls → Export playlists**. This updates `plugins\gta6-custom-radio\Vice Air Playlists.html` without leaving the game. Open that page later and select a song’s Spotify or YouTube Music search link. Choose the right recording in the player. Export again after edits to update the page.

These lists contain bookmarks only. They don’t save audio, sync account Likes, search streaming catalogs inside the game or automatically play a whole mix. The local lists and HTML export contain your listening choices. Keep them private.

## Optional audio

### After Hours · R5.2 Preview 1

[Install the untested preview](../R5.2-preview1.md) over public R5.1b. Under **Playback → DJ & news**, choose Studio Male or Studio Female to hear the expanded catalog. The reporter can also play with Fennec. When changing Studio voices, the DJ keeps your place in the same script list.

### News Desk

With P4 installed and the game closed, extract the News Desk ZIP and copy **ViceAirNews.bank** to `scripts\vice-air`, beside `vice-air.png`. Back up an existing bank first. Enable **Playback → DJ & news → Radio DJ** and **Local updates**. Alternate takes rotate over time. Removing the bank restores the R4 selection.

> “Thanks to the Vice Beach eyewitness who sent us twelve minutes of his forehead. Flip the phone, Rudy.”
>
> — Studio return, News Desk

**Game news interval** is a separate experiment. Zero keeps it off. With game audio enabled and a powered car tuned to Custom, try one minute for a short test. A track change makes a search possible. It may skip a bulletin, pick another spoken segment or briefly interrupt music. The public package excludes game audio and the game-derived advertising list.

### Fennec by MathGus

[**Download the original voice pack**](https://github.com/jon2281/Vice-Air-Radio/releases/download/r5.2-preview1/Vice-Air-Fennec-Original.zip) · [MathGus Radio](https://mathgus.github.io/) · [Creator permission](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80#issuecomment-7930044245)

Close the game and extract the ZIP. If already installed, keep your existing pack. Otherwise back up any previous **dj** folder outside the game, then copy **dj** into **plugins/gta6-custom-radio** beside **dj-r4**. Select **Playback → DJ & news → DJ voice → Fennec**. The 140 original recordings are ready to play. No conversion is needed.

#### Alternative for an existing source pack

The optional [importer](https://github.com/jon2281/Vice-Air-Radio/releases/download/phone-p4/Vice-Air-Fennec-Importer-P4.zip) works offline on a compatible pack you have permission to use. It contains **no voice recordings**. See [the original project](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80) and the exact revision in **START HERE.txt**.

1. Install Python 3.11 or newer for Windows. In the extracted importer folder run `py -m pip install numpy soundfile==0.14.0`, then `py import_fennec.py`.
2. Choose the original **mathgus** folder containing `lines.json`, then a separate empty output folder. Conversion creates **dj** with 100 host lines and 40 returns. The converter doesn’t install anything into the game.
3. With the game closed, back up any existing `plugins\gta6-custom-radio\dj` folder elsewhere. Copy the new **dj** folder there. Keep **dj-r4** intact.
4. Open **Playback → DJ & news → DJ voice → Fennec**. To undo, choose a Studio voice and restore your previous **dj** folder with the game closed.

## Quick fixes

| What you see or hear | Try this first |
| --- | --- |
| Installer rejects the file | Check that this is public R4, with P1 restored first. Keep the backup and use the matching installer. |
| No track selected | Check the service in the header, start a song there, then try Play. Use the dedicated Chrome music window for YouTube Music. |
| Two songs at once | Pause the unused desktop player, check **Use game audio**, then tune the car to Custom. |
| No DJ between two songs | Check the spacing and wait for another track change away from dialogue or a call. |
| No heart | Wait for a title and confirm the radio data folder is writable. Avoid editing lists with the game running. |
| App disappears | Return to the phone home screen, release the button and reopen. Include the VISE version and any focus change in your report. |

[See the test checklist and planned fixes](ROADMAP.md) · [Report a problem](https://github.com/jon2281/Vice-Air-Radio/issues/new)
