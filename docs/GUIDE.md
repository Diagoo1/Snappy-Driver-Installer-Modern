# Guide

[Project](../README.md) · [العربية](GUIDE_AR.md)

## Explore the workspace

### Drivers — from scan to an explicit choice

- Browse graphics, chipset, audio, network and other device categories.
- Use **Recommended view** for a focused list, or turn it off in **Match filters** to inspect every available match.
- Expand a device to compare versions. Select the exact version you intend to install; select it again to clear it.
- Open the details dialog for comparison, hardware identity and engine metadata. Stars express relative matching priority, not a safety or quality score.
- Keep your place while making selections; selected versions and expanded categories survive list refreshes.

### Installation — review, progress and results

The installation page opens from the reviewed selection. It identifies reinstalls separately, displays the queue and reports each operation's outcome. A required restore point is requested before installation; if Windows cannot create it, installation stops with the actual reason.

**Reinstalling the same version:** expand the device and select its installed-version row when an eligible matching local package exists. Installed Windows metadata alone is not a driver archive. Add/download that version's package and rescan if it is missing.

### Driver-pack updates

A notice on the Drivers page opens the download center. Review new/local versions, packages for the last scan, filters, per-file progress, speed, ETA and peers. The optional startup check downloads metadata only. [Update-center guide](UPDATE_CENTER.md).

### Library, diagnostics and settings

Manage pack/index locations, inspect downloads and sharing, export local reports and use the available maintenance tools. Compatibility preview stages another Windows/architecture target until **Apply**; **Restore default** returns to this computer and rescans. Installation is disabled while previewing another target.

Settings include language/RTL, theme, motion, interface size and the project's release channel. Preferences are stored in Windows Registry, with no adjacent INI file.

## Compatibility & Beta status

| Area | Current scope |
| --- | --- |
| **Matching engine** | Embedded, pinned SDIO Origin; external SDI/SDIO executables are not launched. |
| **SDI / SDIO libraries** | Auto-detected layouts. Compatible SDW 0x204/0x205 indexes are copied into a private cache; unsupported indexes can be regenerated from local archives. Source library indexes remain untouched. |
| **Windows / architecture** | Static x86 build targeting XP–11, with an embedded x64 installation helper. Older Windows and actual 32-bit hosts still need validation. No native ARM64 build. |
| **Hardware operations** | Real installs, restore creation, backup and reboot still need controlled hardware/VM testing. Read-only scans and fixture tests are recorded separately. |
| **Application updates** | A Beta build finds newer Beta and stable releases; a stable build finds stable releases only. Version 0.23.9 as published checks stable releases only, so its next update is a manual download. |

Both library layouts were tested using the same supplied SDI R2600 pack library and returned equal device/candidate counts. This does not certify every fork's index format or universal Windows compatibility.

[Validation results](VALIDATION.md) · [Engine provenance](ARCHITECTURE.md) · [SDI/SDIO parity audit](SOURCE_PARITY_AUDIT_AR.md) · [Restore behavior](RESTORE_BEHAVIOR.md)

## Build from source

Use the single **`BUILD.cmd`** menu for setup, builds and checks:

```bat
BUILD.cmd -PrepareStaticQt
BUILD.cmd -SkipSourceDownload
BUILD.cmd -MatchingOnly
BUILD.cmd -RunTests
BUILD.cmd -Help
```

[Build instructions](BUILDING.md) · [Changelog](../CHANGELOG.md) · [License notices](licenses)

Build outputs, private reports, caches and vendor checkouts are excluded from Git. The Sidra Pro interface font is included under SIL OFL 1.1 and fingerprint-checked during bootstrap.

## Library updates and appearance

Choose Automatic / SDI / SDIO and Never or a manual, startup, hourly, launch-count or dated metadata check under **Settings → Driver library updates**. This also works without an existing library. The schedule runs while the application is open; overdue time-based checks run after reopening.

**Manual** hides the home update notice after reopening until you check again; **Never** hides it entirely. Settings → Check now opens the Download center and checks fresh metadata.

### Automatic appearance

The palette button in the title bar and **Settings → Appearance** offer the same looks: follow Windows, Light, Dark, and Modern Color in light or dark. **Following Windows** is the default until you choose a look: Windows 10/11 follow the current app theme, while older Windows uses light. Choosing another look saves it and stops following Windows; choose the Windows option again to return. Light and Dark have neutral pages, while the other looks carry the application color. **Choose colors…** in the same menu sets one color or a blend.
