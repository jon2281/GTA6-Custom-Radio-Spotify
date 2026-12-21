[← Vice Air](../README.md) · [Phone walkthrough](../docs/README.md) · [Test plan](../docs/ROADMAP.md)

# Phone P4 source and checks

For a playable build use the [Phone P4 release](https://github.com/jon2281/Vice-Air-Radio/releases/tag/phone-p4). This directory is for reviewing, building and testing the changes. The Windows installer ZIP also includes the modified radio source, tests, build instructions and notices.

## Reproduce the source changes

1. Check out [Custom Radio 1.9.2 at 1611dcc](https://github.com/kunaiss/GTA-6-Custom-Radio-Station/tree/1611dcc19b1865d064e83963eb59d6f5effb78c9). Keep the upstream inputs in place.
2. Apply the [public R4 patch](../Custom-Radio-R4-v1.9.2.patch.txt), then the [P4 patch](R4-to-Phone-P4.patch.txt). Skip P1. Both patches applied in sequence on a clean checkout and all 36 P4 file changes matched our public build sources after line-ending normalization.
3. See [BUILD.txt](BUILD.txt) for prerequisites and commands. The [installer](PhoneSetup.cs) uses MSDelta against the exact public R4 plugin. Fresh builds may have different hashes.

## What to review

| Area | Start here |
| --- | --- |
| Input and focus | [Controller and phone tests](vice_phone_test.cpp) · [Handset surface](surface_test.cpp) |
| Artwork and menus | [Renderer tests](handset_art_test.cpp) · [Preview screens](../docs/README.md) |
| Local library | [Favorites and mixes](favorites_test.cpp) · [HTML export](page_test.cpp) |
| Capture | [Rate tests](rate_test.cpp) |
| News Desk | [Voice credits and instructions](NEWS.txt) · [Local scripts](P2-local.json) · [Studio returns](P2-studio.json) · [Render script](render.py) · [Packer](pack-news.ps1) · [Manifest](P2-audio.jsonl) |
| Fennec | [Offline importer](import_fennec.py) · [Requirements and pack revision](FENNEC.txt) |

P2 in the News Desk filenames identifies the recording session. Keep the original pack and converted audio on your PC. The importer has no bundled Fennec recordings. See [GPL-3.0-or-later](../LICENSE), the included third-party notices and the [upstream license](https://github.com/kunaiss/GTA-6-Custom-Radio-Station#license).
