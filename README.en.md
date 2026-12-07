# Kepyur (Wi-Fi_VRX fork)

[日本語](README.md) | English

> **This repository is a fork of [Kepyur](https://github.com/gilankpam/kepyur) by gilankpam** (GPL-2.0), not the
> original project. What this fork changes:
>
> - The **TP-Link Archer T3U Nano** (`2357:012e`) is recognised, but its plug is USB 2.0, so it can't show
>   video (checked with the web version on Windows; see the adapter table below).
> - The **Buffalo WI-U3-866DHP** (`0411:03d0`) is added experimentally: the T4U v3's RTL8812BU on USB 3.0 (untested).
> - **HDZero Nano 90 540p90 / 540p60** are decoded live (not yet tested on air).
> - **The app speaks Japanese** (web, Android, Quest) where the device or browser language is Japanese.
> - **A portable exe of the web version:** no install and no internet, just double-click it (see "Portable" below).
>
> The full list is in the [changelog](CHANGELOG.md). Releases, the web version and issues below are this fork's; for
> the original project see [gilankpam/kepyur](https://github.com/gilankpam/kepyur).

**Watch FPV video on your phone or Meta Quest, analog and HDZero, with a USB Wi-Fi adapter.**

![Scanning: live HDZero video on the left, the channels found so far on the right](docs/scanning.jpg)

<img src="docs/manual-tune.jpg" width="49%" alt="Tune manually: the channel grid, with recent channels on the left"> <img src="docs/settings.jpg" width="49%" alt="Settings: video options, each marked if it costs more CPU">

Plug a TP-Link Archer T4U v3 into your phone or headset, hit Scan, and Kepyur finds every analog and HDZero
video signal in the air and shows you the one you pick. Spectate a race, follow a friend's flight, or keep an
eye on your own quad, with no goggles and no receiver module.

## What it does

- **Analog and HDZero in one app.** One scan finds both: analog across the 5.8 GHz bands (NTSC and PAL, in
  colour) and HDZero on R1–R8 (960 × 720, with the pilot's OSD drawn over the picture). The Nano 90's 540p90 and 540p60
  (720 × 536) are supported experimentally (Settings → Video → HDZero mode; Auto, the default, follows the VTX).
- **Meta Quest 3 / 3S.** An immersive mode with the picture fixed in front of you like goggles, over black or
  your room (passthrough). Adjust the picture size and distance to taste.
- **Two antennas.** The adapter's two antennas are combined for a cleaner picture that holds through fades
  (Settings → Video → Diversity → Combine). Best is there if you want less CPU: it receives on the better
  antenna alone. For now the change from one antenna to the other is a bit rough on HDZero: the picture can
  glitch briefly when it switches.
- **Built for spectating.** Your last-used channels on the start screen, a manual tune grid, signal and
  latency at a glance, warning stripes at the screen's edges when the signal fades, and the last frame kept on screen after a
  signal loss, so you can see where the drone went down.
- **Low latency.** Measured and shown on screen: about 13 ms on a Quest 3S with HDZero.
- **In the browser too.** The [web version](https://yanazoo.github.io/Wi-Fi_VRX/) runs the same receiver in
  Chrome or Edge on a computer, analog and HDZero, with the phone app's screens: a laptop ground station
  with nothing to install. It also works offline and can be installed as an app.

## What you need

- A supported **USB Wi-Fi adapter** (see below).
- An **Android phone** (Android 10 or newer, 64-bit) with a USB-C OTG adapter, or a **Meta Quest 3 / 3S**.

## Supported Wi-Fi adapters

| Adapter | USB ID | Status |
|---|---|---|
| TP-Link Archer T4U v3 | `2357:0115` | Tested |
| TP-Link Archer T3U | `2357:012d` | Tested |
| TP-Link Archer T3U Plus | `2357:0138` | Tested |
| TP-Link Archer T3U Nano | `2357:012e` | Recognised, no video: same chip, but its plug is USB 2.0, so the app says "This adapter is USB 2 only" (checked with the web version on Windows) |
| Buffalo WI-U3-866DHP | `0411:03d0` | Experimental, untested: the T4U v3's RTL8812BU (per Linux rtw88's id list) on USB 3.0, so video should work. On Windows switch it to WinUSB with Zadig |
| Other RTL8812BU adapters with Realtek's own ID | `0bda:b812` | Should work, untested |

Have another USB 3 adapter that [devourer](https://github.com/OpenIPC/devourer) supports? It can be supported
too: [open an issue](https://github.com/yanazoo/Wi-Fi_VRX/issues) with the adapter's name and USB ID.

## Get it

Download the latest APK from the [Releases page](https://github.com/yanazoo/Wi-Fi_VRX/releases):

- `kepyur-vX.Y.Z-android.apk` for Android phones
- `kepyur-vX.Y.Z-quest.apk` for the Meta Quest 3 / 3S (sideload it with developer mode on)

Newer releases install over older ones. See what changed in the [changelog](CHANGELOG.md).

On the Quest, open the channel list and settings by pinching with your left hand, palm toward you, or by
pressing the left controller's ≡ button.

## Web version

**https://yanazoo.github.io/Wi-Fi_VRX/**: plug the adapter into your computer, click Connect, and use your
monitor as the video receiver. Works in Chrome and Edge (Firefox and Safari have no WebUSB). It is the phone
app in a browser window: analog and HDZero (with its OSD), both antennas, the channel panel, manual tune,
Settings and the readout.

- **At the field without internet:** open the page once at home. After that it loads offline, and Chrome or
  Edge can install it as an app (the install icon in the address bar).
- **Keys:** `C` the channel list, `S` stats, `F` full screen, `Esc` closes. Move the mouse over the picture for
  Tune, Stats and Settings.
- **HDZero needs a fast enough computer** and a steady USB 3 link at 40 MS/s. If yours can't keep up, the
  picture stutters and the readout and edges say so (dropped frames, "USB link unstable"). Analog is watched at
  20 MS/s, which leaves the link twice the time.

- **Windows:** swap the adapter's driver for WinUSB once with [Zadig](https://zadig.akeo.ie/) (Options → List All
  Devices → the adapter, e.g. "802.11ac NIC" with USB ID 2357 0115 → WinUSB → Replace Driver). The page walks
  you through it under "First time on Windows?". Untested so far: reports welcome (open the page with `?debug`
  and use Copy report).
- **Linux:** keep the `rtw88_8822bu` driver off the adapter and give your user access to it (a udev rule).
- **macOS:** nothing to set up.

### Portable (no install, offline)

Download `kepyur-portable.exe` (Windows; `kepyur-portable-arm64.exe` for Windows on ARM) from
[portable-latest](https://github.com/yanazoo/Wi-Fi_VRX/releases/tag/portable-latest) and double-click it: nothing to install, no internet needed, and it runs from a USB stick.

- The whole web version is inside it. It serves it on this computer only (`127.0.0.1:47851`) and opens it in an
  Edge (built into Windows 10 / 11) or Chrome app window; closing that window ends the program.
- Settings and the adapter permission are kept in a `kepyur-data` folder beside the exe (or in your local app
  data where that folder cannot be written).
- The Windows driver step above (WinUSB with Zadig) is still needed once.
- The exe is unsigned: SmartScreen may say "Windows protected your PC" the first time (More info → Run anyway).
- Also for Linux (`kepyur-portable-linux`) and macOS on Apple silicon (`kepyur-portable-macos`).
- GitHub Actions rebuilds it on every push to main.

## Known issues

- **Quest:** the picture freezes for about 2.5 s once every one to four minutes while the app restarts the
  adapter. How often depends on the USB-C adapter between the headset and the Wi-Fi adapter, so try another
  one or a shorter path.

## Building and technical notes

How it works, how to build it, and the measurements behind it are in [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

The analog decoder's weak-signal work and comb filter are [fpvDROID](https://github.com/Auburn/fpvDROID)'s, a fork of
kepyur; its picture processing came from [Play RX](https://github.com/scerstt/PlayRX).

Kepyur stands on [wifi-sdr](https://github.com/snokvist/wifi-sdr) and [devourer](https://github.com/OpenIPC/devourer),
which turn the adapter's Wi-Fi chip into a software-defined radio.

## License

GPL-2.0 (wifi-sdr is GPL-2.0-only): see [LICENSE](LICENSE). The fonts included from other projects are listed
with their licenses in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Kepyur is an independent project, not affiliated with or endorsed by HDZero, Divimath, TP-Link or Meta.
