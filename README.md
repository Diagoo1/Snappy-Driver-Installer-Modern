<div align="center">

<img src="docs/images/banner.png" alt="Snappy Driver Installer Modern" width="460">

# Snappy Driver Installer Modern · مدير تعريفات الأجهزة

**The Snappy engine, in a calmer program.**
It scans your computer with the SDIO matching engine, compares your drivers with your library, and installs only what you choose.

**[Before and after: the website →](https://diagoo1.github.io/Snappy-Driver-Installer-Modern/?lang=en)**

<p><a href="README.md"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/lang-en-on.png" alt="English" height="32"></a><a href="README_AR.md"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/lang-ar-off.png" alt="العربية" height="32"></a></p>

<p>
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/download/v0.23.14/SnappyDriverInstaller.exe"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/get-setup-en.png" alt="Download the EXE" height="58"></a>
  <a href="https://diagoo1.github.io/Snappy-Driver-Installer-Modern/?lang=en"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/website-en.png" alt="Website" height="58"></a>
</p>
<p>
  <img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/windows-en.png" alt="Windows XP – 11" height="32">
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/tag/v0.23.14"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/release-en.png" alt="Latest release" height="32"></a>
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/downloads-en.png" alt="Downloads" height="32"></a>
  <br>
  <img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/languages-en.png" alt="40 languages" height="32">
  <a href="LICENSE-GPL-3.0.txt"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/license-en.png" alt="GPL-3.0" height="32"></a>
</p>

</div>

<p align="center"><img src="docs/images/hero-en.jpg" alt="Snappy Driver Installer Modern" width="900"></p>

> **Public Beta, version 0.23.14.** An independent program, not the official Snappy Driver Installer. Real driver installation and older Windows versions still need testing: see [what was tested](docs/VALIDATION.md).

## What you get

| | |
|---|---|
| 🧩 **Drivers** | Devices grouped by type, with your version and its state. Open a device to compare the versions in your library. |
| 🎯 **Recommended** | A short list of the engine's best matches, or every match with your own filters. |
| ✅ **Review first** | Nothing is installed before you see the list and confirm it. |
| ↩️ **Way back** | Can ask Windows for a restore point, and keeps a checked copy of each driver it replaces (Windows Vista and later). |
| 📦 **Your old library** | Finds SDI and SDIO folders by itself, and scanning leaves their indexes untouched. |
| 🌐 **Downloads** | Compares the packages online with yours, with speed, time left, pause and resume. |
| 🩺 **Diagnostics** | Processor, memory, board, BIOS and devices on cards. Save a report. |
| 🧰 **Tools** | Driver backup, extraction, index repair, a portable USB library and Windows tools. |
| 🎨 **Your look** | Modern Color, light, dark or automatic, with any colour or blend. |
| 🌍 **Forty languages** | English and Arabic (right to left) are complete. The others still show some English. |
| 🔄 **Updates** | Finds a new release here and downloads it when you agree. |

## Install

1. Download **[SnappyDriverInstaller.exe](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/download/v0.23.14/SnappyDriverInstaller.exe)**. It is one file, with no setup and no extra DLLs.
2. Put it beside your driver library, or choose the folders in the program:

```text
SnappyDriverInstaller.exe
drivers/                driver packs (.7z)
indexes/SDI or SDIO/    the indexes of the library
```

3. Open it, scan, and review before you confirm. No library yet? Download the packages you need from **Driver packages**.

| You need | |
|---|---|
| **Windows** | Built for XP to 11, 32 and 64-bit. Tested on Windows 11 only so far |
| **A library** | An SDI or SDIO library, or an internet connection. Drivers are not inside the EXE |

> **Windows may say "Windows protected your PC"**, because the file is not signed with a paid certificate. Check that you downloaded it from this page and compare its SHA-256 with the one on the [release page](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/tag/v0.23.14).

## A look inside

| | |
|---|---|
| <img src="docs/screenshots/en-light/01-drivers.png" alt="Drivers" width="100%"> | <img src="docs/screenshots/en-light/02-driver-versions.png" alt="Versions" width="100%"> |
| **Drivers**: grouped by type, with the state of each one | **Versions**: the choices of one device |
| <img src="docs/screenshots/en-light/03-diagnostics.png" alt="Diagnostics" width="100%"> | <img src="docs/screenshots/ar-dark/06-settings-appearance.png" alt="Settings" width="100%"> |
| **Diagnostics** | **Settings**, in Arabic and dark |

The pictures use sample data. **[Every screen →](docs/GALLERY.md)**

## Good to know

- **Matching** is done by the engine of Snappy Driver Installer Origin, built into the program. The stars show matching priority, not quality or safety.
- **If a restore point was asked for and Windows cannot make it,** the installation stops and shows the real reason.
- **To reinstall the same version** you need its driver pack. What Windows already installed is not enough.
- **Not included:** a native ARM64 version.
- **Your data stays on your computer.** Settings are in the Windows Registry, and nothing about it is uploaded by itself.
- **Driver packs you download are shared** with other users by torrent, at a limited speed. You can turn that off in the download center.

## More

[Guide](docs/GUIDE.md) · [Downloads and updates](docs/UPDATE_CENTER.md) · [Old commands and scripts](docs/LEGACY_COMPATIBILITY_AR.md) · [Build from source](docs/BUILDING.md) · [What was tested](docs/VALIDATION.md) · [Changelog](CHANGELOG.md) · [Report a problem](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/issues/new?template=bug_report.yml)

## Support

If the program is useful to you, a ⭐ on GitHub or a coffee keeps it going.

<p align="center">
  <a href="https://paypal.me/Diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/paypal-en.png" alt="PayPal" height="58"></a>
  <a href="https://ko-fi.com/diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/kofi-en.png" alt="Ko-fi" height="58"></a>
</p>

## Credits

- Interface, integration and icon: **Tarek Sadek · Diagoo1** · [Contact](mailto:tarek.sadek44@gmail.com)
- Matching and installation engine: [Snappy Driver Installer Origin](https://www.glenn.delahoy.com/snappy-driver-installer-origin/) by Glenn Delahoy and its contributors, based on the original Snappy Driver Installer. Their rights are preserved, and this project is not affiliated with them.
- Font: [Sidra Pro](https://github.com/Orvana-Hotels/sidra-pro) (SIL OFL 1.1)
- License: [GPL-3.0](LICENSE-GPL-3.0.txt). Other parts keep their own: [notices](docs/licenses)

---
<p align="center"><a href="https://github.com/Diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/signature-en.png" alt="Tarek Sadek" height="58"></a></p>
