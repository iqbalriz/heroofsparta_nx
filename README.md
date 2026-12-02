<div align="center">

<img src="launcher/icon.jpg" alt="Hero of Sparta" width="160">

# heroofsparta_nx

**Hero of Sparta for Nintendo Switch**

An unofficial Nintendo Switch native wrapper for the 32-bit Android release of  
**Hero of Sparta** (Gameloft, 2011).

[![Nintendo Switch](https://img.shields.io/badge/Nintendo_Switch-Homebrew-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](#)
[![Version](https://img.shields.io/badge/Version-0.1.0-4C8BF5?style=for-the-badge)](#)
[![Architecture](https://img.shields.io/badge/AArch32-32--bit_Native-6A1B9A?style=for-the-badge)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)

</div>

---

## About

`heroofsparta_nx` is a native wrapper that runs the 32-bit ARM Android build of **Hero of Sparta HD 1.1.4** (`com.gameloft.android.GAND.GloftSPAW.ML`, the Motorola Xoom build) on Nintendo Switch.

It loads the game's original `libheroofsparta.so` (Gameloft's own OpenGL ES 1 engine) and recreates what the game's Java side did: the OpenGL ES 1 context, the activity lifecycle, touch input, the sound player, the intro movie, the data folder, and the answers the game asks of a phone.

Because the Tegra X1 CPU in the Nintendo Switch natively supports 32-bit ARM (AArch32) execution, the game code runs **directly on the hardware at full native speed**, with no CPU emulation.

> [!NOTE]
> **No game code or assets are included in this repository or in the release.**  
> Users must supply their own legitimate copy of the game's APK and data folder.

---

## Features

- **Full Native Performance:** Runs natively on the Switch ARM Cortex-A57 CPU in AArch32 mode, at the game's original speed (its frames are held to 45 ms, as on Android).
- **Hardware-Accelerated Graphics:** OpenGL ES 1 (the game's fixed-function renderer) via `mesa32` (Nouveau). The game draws at the Motorola Xoom's 1280x752, which the Switch scales to the screen.
- **Touchscreen & Controller Support:** The game is made for touch. Touch works as on mobile; on a controller the left stick is the on-screen move pad, the buttons press the game's attack, block and pause buttons, and the right stick moves a **virtual cursor** (A taps) for the menus. `buttons.txt` can move the buttons.
- **Sound:** The game's music and effects (Ogg Vorbis) played through the Switch's audio output.
- **Intro movie:** The intro (MP4) plays at the start (decoded by FFmpeg, LGPL). Any button or a touch skips it, and `movies = false` in `config.ini` turns it off.
- **SaltyNX overlays:** With [SaltyNX](https://github.com/masagrator/SaltyNX) 0.7 or later installed, the frame rate and resolution show in Status Monitor and its forks. `[overlays] saltynx = false` in `config.ini` turns it off.
- **Saves & HOME menu:** Progress and settings are saved in the game's own folder on the SD card; HOME and sleep pause and resume the game.
- **Atmosphère & Sphaira Integration:** A dedicated launcher NRO registers a HOME menu forwarder icon.

---

## Requirements

### For Players
- A Nintendo Switch running **Atmosphère** custom firmware.
- The [Sphaira](https://github.com/ITotalJustice/sphaira) homebrew menu (Important: you need to install Sphaira's forwarder, otherwise the port won't work — the system would start it as a 64-bit program instead of 32-bit).
- A copy of **Hero of Sparta HD 1.1.4** for Android (`com.gameloft.android.GAND.GloftSPAW.ML`), the APK with `lib/armeabi/libheroofsparta.so` inside. The name of the APK does not matter.
- The game's data folder from an Android device: `gameloft/games/hos` (the APK does not contain the levels, graphics and sounds).

---

## Installation Guide

1. Download the latest release from the [Releases](../../releases) tab:
   - `heroofsparta_nx_0.1.0.zip`
2. Copy the `switch/heroofsparta_nx/` folder from the ZIP to the root of your SD card, so you get:
   ```text
   sdmc:/switch/heroofsparta_nx/
   ```
3. Place your APK and your game data inside that folder:
   - `heroofsparta_nx.nro` is already there (from the ZIP).
   - Copy your APK into `sdmc:/switch/heroofsparta_nx/` (the name of the apk does not matter).
   - Copy your phone's `gameloft` folder into `sdmc:/switch/heroofsparta_nx/` (it holds `games/hos/`).
4. The final folder structure on your SD card must look like:
   ```text
   sdmc:/switch/heroofsparta_nx/
   ├── heroofsparta_nx.nro
   ├── your-game.apk
   └── gameloft/
       └── games/
           └── hos/
               ├── texturesSPAW
               ├── models
               ├── sprites
               ├── TEXT_EN
               ├── ...
               ├── 0.ogg ... 94.ogg
               ├── m_0.ogg ... m_15.ogg
               └── intro.vdo
   ```
5. Launch **Sphaira** on your Switch:
   - Navigate to **Homebrew** › **Hero of Sparta**.
   - Choose **Install Forwarder**.
   - Return to the Switch HOME Menu and launch the game directly from its icon!

The first start unpacks the game's library from the APK (a few seconds, with a progress bar; again only when the APK changes).

---

## Controls

| Input | Action |
| :--- | :--- |
| **Touchscreen** | Direct touch controls (identical to the mobile version) |
| **Left Stick** | Move (the on-screen move pad) |
| **Right Stick** | Move the cursor (it fades out when not moved) |
| **A** | Tap with the cursor (menus, SKIP, dialogs) |
| **Y** | Attack (the sword button: tap or hold) |
| **B** | Block (tap or hold) |
| **X** | Focused Kill (the blue button that shows over a weakened enemy) |
| **R** | Switch weapon (the button at the top right) |
| **L / R / ZL / ZR** | During a Focused Kill: tap the skull mark in that corner (top left / top right / bottom left / bottom right) |
| **D-Pad ↑ / ↓ / ← / →** | During a Focused Kill: tap the skull mark at the middle of that edge |
| **R3** | During a Focused Kill: tap the skull mark in the middle of the screen |
| **L3** | Ultimate Attack: a slide down in the middle of the screen (when the game asks for one) |
| **− (Minus)** | Pause menu (the temple icon) |
| **+ (Plus)** | The phone's Menu key: closes the pause menu |

### Changing the button places

`buttons.txt` is written to `sdmc:/switch/heroofsparta_nx/` on the first start, every line commented out: they are the defaults above. Each line is `NAME x y` in a 1280x720 picture of the screen: while the button is held, a finger is held there. `NAME` is `A B X Y L R ZL ZR UP DOWN LEFT RIGHT MINUS PLUS RSTICK LSTICK` (`LSTICK` is not held: a press slides a finger 240 pixels down from `x,y`), and `WEAPON x y` is where R presses while the gameplay HUD shows (`WEAPON -1 0` keeps R on the skull mark); `JOY x y r` is the left stick on the game's move pad (a finger at `x,y`, pushed up to `r` pixels). A negative `x` turns a button off (`MINUS -1 0` makes Minus the phone's Back key).

---

## Configuration

`config.ini` is written to `sdmc:/switch/heroofsparta_nx/` on the first start. Changes apply the next time the game starts.

<details>
<summary>All options</summary>

| Section | Option | Values |
| :--- | :--- | :--- |
| `[game]` | `language` | `en` `fr` `de` `it` `es` `pt` `ja`: the phone language the game is told |
| | `movies` | `true` (default): play the intro. `false`: skip it |
| | `frame_ms` | `45` (default): the shortest frame, as the game's Android Java held it (about 22 frames a second). The game moves a fixed step each frame, so a smaller value makes it play faster |
| `[overlays]` | `saltynx` | `true` (default): the frame rate for SaltyNX's overlays. `false`: off |
| `[sound]` | `volume` | 0 to 100 |
| `[graphics]` | `render_size` | `1280x752` (default, the size the game draws at), `1280x720`, `1280x800` |
| `[controls]` | `touch_screen` | `true` / `false` |
| `[display]` | `resolution` | `auto`, `720`, `1080`: the output the picture is scaled to |
| `[performance]` | `boost_cpu_when_loading` | CPU at 1785 MHz until the first picture |
| `[debug]` | `log_input`, `log_sound`, `log_file_access`, `gl_trace`, `log_java_calls`, `gl_selftest`, `boot_log_on_screen` | for bug reports |

</details>

If something goes wrong, `debug.log` and `crash.log` are written next to `config.ini`. For a bug report, turn on `log_input`, `log_sound` or `log_file_access` and send the log.

---

## Not in This Port

The "more games" screen, the web browser, billing and the online features are switched off: the game's Java side answers as the full game on a phone with no network.

---

## Building from Source

### Prerequisites
- Linux (Ubuntu / Debian / Linux Mint recommended), or Windows with PowerShell
- **Docker**
- Git

> [!IMPORTANT]
> **On Windows, run `git config --global core.autocrlf false` before cloning.** With `autocrlf=true` the runtime's scripts and Makefiles are checked out with CRLF line endings and do not run in the Linux container.

### Build Instructions

1. **Clone the repository with submodules:**
   ```bash
   git clone --recursive https://github.com/iqbalriz/heroofsparta_nx.git
   cd heroofsparta_nx
   ```

2. **Pull the required Docker toolchains:**
   ```bash
   docker pull ghcr.io/vita2hos/devcontainer/vita2hos
   docker pull devkitpro/devkita64
   ```

3. **Set up `libnx32`, `mesa32` and `ffmpeg32`:**
   - Compile `libnx32` next to this folder (the build looks for `../libnx32/prefix`):
     ```bash
     git clone https://github.com/aks796/libnx32.git ../libnx32
     ../libnx32/build.sh
     ```
   - Download the prebuilt `mesa32` release into `portlibs32/`:
     ```bash
     tools/get_portlibs.sh
     ```
     (On Windows: `tools\get_portlibs.ps1`.)
   - Build `ffmpeg32` (the intro; FFmpeg 7.1.1, LGPL, downloaded and checked by its script) and copy its `lib/` and `include/` into `portlibs32/` (all three libraries: `libavformat`, `libavcodec`, `libavutil`):
     ```bash
     git clone https://github.com/aks796/ffmpeg32.git ../ffmpeg32
     ../ffmpeg32/build.sh
     cp -rf ../ffmpeg32/prefix/lib ../ffmpeg32/prefix/include portlibs32/
     ```
     Without it the port builds and runs, but the intro is skipped.

4. **Compile the 32-bit program:**
   ```bash
   ./build.sh
   ```
   (On Windows: `.\build.ps1`.) This makes `heroofsparta_nx.nsp`.

5. **Compile the 64-bit launcher NRO:**
   ```bash
   launcher/build.sh
   ```
   The compiled launcher will be located at `launcher/heroofsparta_nx.nro`.

---

## Credits & Acknowledgments

- **Gameloft**: Original creators of the game. Hero of Sparta is a trademark of Gameloft.
- **[aks796](https://github.com/aks796)**: For the [`android32`](https://github.com/aks796/android32) runtime, [`libnx32`](https://github.com/aks796/libnx32), [`mesa32`](https://github.com/aks796/mesa32), and the [`flappybirdsfamily_nx`](https://github.com/aks796/flappybirdsfamily_nx) reference port this family of ports started from.
- **[aks796](https://github.com/aks796)** again, for [`ffmpeg32`](https://github.com/aks796/ffmpeg32) and the movie player of [`pvz_touch_nx`](https://github.com/aks796/pvz_touch_nx) (`pvz_video.c`, MIT), which `hs_video.c` is adapted from.
- **FFmpeg**: The MP4 demuxer and the MPEG-4 and AAC decoders that play the intro (LGPL v2.1+, linked statically; source at ffmpeg.org).
- **[muhilhammau](https://github.com/muhilhammau)**: For the Gameloft ports (`shadow-guardian-nx`, `tintin-nx`, `9mm-nx`, `Backstab-NX`) whose findings helped this one.
- **[masagrator](https://github.com/masagrator)**: For SaltyNX and its NX-FPS shared block, which the overlays read.
- **[StevensND](https://github.com/StevensND)**: For documenting in [`nfsmw-nx`](https://github.com/StevensND/nfsmw-nx) how a homebrew program can feed SaltyNX's overlays; `hs_saltynx.c` follows that description.
- **Andy Nguyen (TheOfficialFloW) & fgsfds**: Dynamic `.so` loader implementations.
- **xerpi**: For `vita2hos`, pioneer of AArch32 native execution on Switch.
- **Switchbrew**: For `libnx` and tools.
- **ITotalJustice**: For Sphaira.
- **Sean Barrett**: For `stb_vorbis` (public domain / MIT).
- **Rich Geldreich**: For `miniz` (MIT), which reads the APK.

---

## License

This project is licensed under the [MIT License](LICENSE).
The game is by Gameloft. This project is not affiliated with or endorsed by Gameloft or Nintendo.
