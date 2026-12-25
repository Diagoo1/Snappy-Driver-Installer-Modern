# Changelog

## 0.23.14 Beta

- Bring the interface of DriverPack Modern to this application: a tinted page header with line drawings, rounded tabs, one row of device-type tiles, an opening scene and calmer motion. The name, logo, features and original blue and green stay.
- Offer four looks: Light and Dark with neutral pages, and Modern Color, light or dark, which carries the application color.
- Give the head of every group its own tone, so it is clearly separate from the page in every look.
- Keep the program name readable on the light window frame, and start the search hint on the correct side for left-to-right languages.
- Stop pages from repainting while nothing changes; an idle window no longer uses the processor.
- Translate the new screens in the other 38 languages. Some older texts there are still in English.
- Add a project website with a comparison, a gallery and a getting-started guide.

## 0.23.13 Beta

- Start the torrent download at once when the website does not hold a driver pack. The application used to ask the website twice for every block first, which delayed large SDIO packs with no visible progress.
- Start without an error when no driver library is present yet. With no saved folders, the application lost its default `drivers` and `indexes` folders and showed "Invalid path"; it now opens Driver packages and keeps the folders beside the application.

## 0.23.12 Beta

- Back up the current driver of each device before replacing it (Windows Vista and later). If the copy cannot be made and verified, that driver is not installed. The option is on by default in Install options.
- Restore a saved driver from Tools or from the installation results. Every file is checked against its recorded SHA-256 first, and the restore needs confirmation and administrator access.
- Show the reason on the results page when a driver is refused before Windows is asked to install it.
- Redesign the interface: flat cards, one accent color, one table style, one row per setting, and the main action beside the page title.
- Use Sidra Pro (SIL OFL 1.1) for every language, embedded under a private name so an installed copy cannot change the layout.
- Fit all 40 languages at the smallest window: long captions become icons with tooltips, and settings controls wrap instead of leaving the window.
- Rewrite 473 machine-translated Arabic texts, and remove fragments of other texts from the remaining languages.
- Choose the application color in Settings: the original blue and green, eleven more blends, twelve colors, or any color of your own. The frame, buttons, icons, cards and both modes follow at once, and readability is kept.
- Correct the other 38 languages: 73 main-screen texts are maintained by hand, and machine translations that had moved to another text, lost their beginning or had the wrong meaning are removed. English is shown for those.
- Give every drop-down list, menu and options panel the same corners, width rule and highlight, and mark keyboard focus and hover with a softer fill instead of a frame.
- Name the application file `SnappyDriverInstaller.exe`. Settings are kept. The updater of 0.23.11 and older looks for the previous name, so those copies need one manual download.

## 0.23.11 Beta

- Reject drivers for another architecture or a newer Windows when their INF names a Windows build missing from the engine tables. Official SDIO 2.0.10 has the same fault: it treats such a driver as valid everywhere.

## 0.23.10 Beta

- Offer newer Beta releases to Beta builds; the previous check looked at stable releases only and could never find one.
- Report the application version from `--version`, bug reports and the updater through one shared constant.
- Repaint only the moving dots on the scan screen instead of the whole window on every frame.
- Until the user chooses, follow the Windows animation setting and keep motion off over Remote Desktop.
- Restore the exact driver selection after the application reopens as administrator; installation still needs confirmation.
- Fix source builds from a fresh clone: the bundled Cairo license fingerprint matched Windows line endings only.
- Write a local crash report and minidump to `logs` when the application stops unexpectedly; nothing is uploaded.
- Closing the application now stops a running driver backup instead of waiting for Windows without a limit.
- Accept the official SDIO driver catalog again: it is now a v1+v2 hybrid torrent with repeated padding names, which 0.23.9 rejects.
- Recognize Windows 11 26H2 (build 26300) and five other builds, from the official SDIO 2.0.10 tables; the matching algorithm is unchanged.
- Group devices by the untranslated Windows class, so categories and icons also work on Arabic and other translated Windows.
- Warn before installing a network driver while the application or its driver packs are on a network folder.
- Let `BUILD.cmd` run from PowerShell 7.

## 0.23.9 Beta

- Add subtle alpha shadows around project messages, dialogs, menus, dropdowns and options popovers, with reserved transparent gutters and no live blur effect.
- Credit Tarek Sadek for the application icon in About and repository attribution, alongside preserved original-engine/component rights.
- Add a ready-to-copy Arabic forum announcement using GitHub-hosted gallery images and clearly identified Beta/testing limits.

## 0.23.8 Beta

- Give the installation queue a rounded gradient header with driver/status/time icons and responsive column widths.
- Draw one continuous installation-row divider below all columns, including status pills.
- Measure total operation and per-driver active processing time with a monotonic clock; freeze on finish/failure/cancellation and reset on retry. Waiting rows have no invented duration or ETA.

## 0.23.7 Beta

- Remove horizontal separators from the main driver list while keeping download-table separators.
- Composite the scan snapshot over the resolved project background rather than the native light Window palette, preserving fractional DPI.
- Keep the saved manual Light/Dark preference on later launches; Auto remains available explicitly.

## 0.23.6 Beta

- Paint one continuous download-row separator across all seven columns, including progress and status cells.
- Add a vector moon/sun action to the titlebar, synchronized with the Settings dark-mode switch and saved preferences.
- Default to Follow Windows theme when no explicit theme mode exists. Windows 10/11 read the current app theme; older Windows uses light in automatic mode.
- React to Windows theme notifications and application activation; manual controls exit automatic mode and preserve the chosen palette.

## 0.23.5 Beta

- Toggle a download package checkbox by clicking anywhere in its row, including progress/version/status cells. Handle the checkbox through the same single toggle path.
- Cancel marking on a drag or a release over another row, keep keyboard Space working while idle, and preserve selection locks during transfers.
- Clarify that application preferences use Registry; the supplied `sdi.cfg` belongs to the separate classic SDI application and is preserved.

## 0.23.4 Beta

- Keep per-file progress tracks and status pills distinct from the hovered package row in light and dark themes, using a contrasting surface and thin rounded border. Retain the actual progress fill and text.

## 0.23.3 Beta

- Bound and center the Download center within the main window and available screen; scroll the content when the parent is compact.
- Reveal and dismiss the reinstall notice with a finite 180 ms height/fade animation, stable inner text layout, rapid retargeting and a direct reduced-motion path.
- Place the download table in a painted shadow card. Round exposed ends of both the moving overall segment and per-file progress fills.

## 0.23.2 Beta

- Keep the selected sidebar background in place with an independent quiet animated hover; clip hover out of the selected surface.
- Fit short dropdowns to their actual rows without reserved search-field space.
- Show a changed reinstall selection warning for three seconds, clear it immediately on deselection and keep installation consent intact.
- Hide the home update notice on a fresh Manual session; add Never to suppress it entirely and disable automatic checks.
- Open the Download center with a fresh catalog check from Settings → Check now, showing available update counts.
- Use tinted metric cards with painted shadows/bottom accents and mark completed catalog checking clearly.

## 0.23.1 Beta

- Add saved Automatic / SDI / SDIO catalog selection, including standalone use without an offline library.
- Schedule metadata checks manually, at startup, by elapsed hours, by launch count or at one local date/time; retain successful-check history and show results on the driver home page.
- Enlarge the download table, allocate a wider per-file progress column and rebalance package/version/status columns across the window.
- Move library update preferences into a dedicated bilingual settings card with Apply and Check now. Schedules run while the application is open and catch overdue time-based checks after reopening.

## 0.23.0 Beta

- Use one interpolated sidebar highlight during hover/click transitions; keep the active page checked and bold on repeated clicks or keyboard activation.
- Show pack/index updates in the driver workspace, with an optional startup metadata check and the official catalog selected from the detected SDI/SDIO library.
- Support classic SDI `Drivers` and `Index/SDI` catalog paths as well as SDIO layouts. Compare local and offered package versions and distinguish missing packages.
- Add a themed download center with current/new versions, scan relevance, selection presets, filters, verified per-file progress, received bytes, live rates, ETA, peers and pause/resume.
- Refresh matching after downloaded files are saved. Keep explicit downloads separate from installation.

## 0.22.1 Beta

- Slide a shared hover surface between sidebar items and animate the selected background/rounded marker together, with finite easing and immediate retargeting. Text and icons remain directly rendered.
- Align shared highlights after compact/expanded layouts and window resizing; snap when motion is disabled and stop animation when navigation is hidden. Preserve RTL and theme support.
- Replace the previous public Beta with this cumulative release; keep one current download while preserving source history and local asset backups.

## 0.22.0 Beta — consolidated release

- Consolidate all accumulated engine integration, offline libraries, downloads, automation, localization and interface improvements into one current public Beta. Earlier release entries below remain the source history.
- Restore the driver list scrollbar only after completing the rebuilt row geometry; repeated selections no longer reset a scrolled list to the top. Disable expansion animations during internal rebuilds while keeping normal user animations.
- Inset category/device chevrons with a wider branch gutter inside the shared rounded category/hover surfaces. Retain the enlarged header, labels and icons.
- Use an inset rounded pill for the active sidebar marker and keep pressed backgrounds within the rounded navigation surface.
- Replace English/Arabic project pages with a structured feature tour, paired gallery, download choices, setup guide, compatibility scope, contributor and support links.
- Explain the absence of a stable update channel while the consolidated release remains a Beta.

## 0.21.12 Beta

- Distinguish the rounded column header with a deep gradient and bright text, separate from quiet category bands.
- Default to eligible local engine recommendations and preserve manual selections in the view. Turn Recommended view off to browse all matches; advanced and explicit legacy filters switch to custom mode. Reset filters restores the recommended preset.
- Replace the thin heading-label warning with a separate padded, rounded reinstall notice. It reflects the actual required/off restore-point preference and disappears when the selection clears.
- Add in-app reinstall instructions: use the installed-version row with a matching local package, review the plan and request the same restore-point prerequisite used for other installations. No protection settings are silently changed.

## 0.21.11 Beta

- Stage compatibility choices until Apply; add project-styled help, compact paired selectors and Restore default with an automatic scan of the current PC.
- Refresh actual Windows matching after installation or a restore-blocked session, waiting for the engine to become idle. Explain pending reboot state.
- Group devices under collapsible category headings, preserve expanded states and use more specific device/category vector icons.
- Show all native alternatives by default; applying the original visibility filters to alternatives is a separate opt-in setting.
- Match reinstalls by normalized installed version rather than requiring identical rank flags; show a selection warning and the 7z package in comparison details. Missing archives still cannot be installed from metadata alone.
- Use quiet Details tags, hand cursors, gradient progress fills and startup interface credits.
- Document the inspected DriverPack restore implementation and Windows' protection requirements without changing OS settings during validation.

## 0.21.10 Beta

- Select all follows every eligible local engine Recommended candidate independently of search/filters; clear-all removes every mark, including hidden/manual choices. A Recommended current-version package is included and retains the reinstall warning.
- Clicking a version row again toggles its radio/selection off. Choose and Selected are quiet status pills rather than prominent buttons.
- Handle double-click details against the current row after selection rebuilds, preserving the selection from before the double-click.
- Animate chevrons over a bounded 160 ms interval alongside the standard tree expansion; stop the timer when idle and respect reduced motion.
- Use the shared card surface, lightweight shadow and faded bottom accent inside driver details, replacing the old solid stripe.

## 0.21.9 Beta

- Use one shared renderer, height, type scale, border and hover treatment for the five driver-workspace commands; every command has a consistent vector icon.
- Replace the ambiguous tools gear with a wrench and use sliders for match filters.
- Paint full-row hover/keyboard selection as one rounded surface, including the expansion arrow and three-dot action area.
- Paint the table header as one continuous rounded band with subtle separators, removing native rectangular backgrounds around the corners.

## 0.21.8 Beta

- Support explicit reinstallation from a matching local same/current Origin candidate, with operation-specific consent and queue labels. Never add reinstalls through bulk selection or install from metadata alone.
- Give driver detail tabs equal full-width space and vector icons, align card typography and use regular-weight device identifiers.
- Make quiet actions and table detail buttons visible before hover, with a clearer icon-led table header.
- Add a direct GitHub releases action, explain the technician compatibility preview, and paint a rounded update activity indicator.
- Balance the developer signature text with its two-beat heart.

## 0.21.7 Beta

- Equalize the five About actions and show an icon with every label.
- Extend directly painted shadows and subtle bottom accents to settings, diagnostic, metric and comparison cards.
- Group the driver toolbar and tree in one card, clarify the header and select alternatives by clicking any row cell; choosing the installed row removes the queued upgrade.
- Paint rounded scrollbar thumbs throughout the Qt interface while retaining native scrolling behavior.
- Explain Windows restore error 1058 concisely and open editable installation preferences when returning from a failed restore; never change the restore requirement automatically.
- Keep the chosen restore/restart preferences across administrator restarts and subsequent sessions.

## 0.21.6 Beta

- Detect SDI/SDIO library layouts, select the relevant index subtree and use an isolated application cache for native scans and maintenance. Compatible SDW 0x204/0x205 indexes are copied; unsupported caches are rebuilt from available local archives.
- Initialize process COM callback security before the original engine's WMI queries, preserve restore API error codes and stop before installation when a required restore point fails. Do not override Windows' restore-point frequency setting.
- Show blocked restore operations with zero installation progress and a System Protection shortcut; remove the live-installation banner.
- Add compact About links, Ko-fi support and an icon-only bug report action. Paint subtle card shadows directly without blur effects or animation.
- Make static engine libraries explicit linker dependencies so incremental builds cannot silently retain an older engine.

## 0.21.5 Beta

- Count selected drivers independently of the restore-point task.
- Intercept non-admin installation before opening the native queue; offer an explicit elevated restart, wait for the original process to exit and require a fresh scan/confirmation.
- Redesign installation review and progress with themed cards, stage indicators and status badges; keep restore/restart summaries accurate.
- Theme multiline inputs globally and clip decorative hero artwork to rounded corners.
- Consolidate build modes and checks in one `BUILD.cmd` entry point, refresh English/Arabic project documentation and provide copy-only forum material.

## 0.21.4 Beta

- Add Report a bug to About and Tools, with a cancelable preview of minimal environment information and no automatic submission or log attachment.
- Provide a bilingual GitHub issue form for reproduction steps and expected/actual behavior.
- Mark the public test release as a GitHub prerelease; keep automatic updates on the stable channel.

## 0.23.13 Beta

- Consolidate the local checkout and Git repository, remove obsolete development snapshots from the active source tree, and organize maintenance tools.
- Replace historical launchers with `BUILD.cmd` and `BUILD_STATIC_QT.cmd`; consolidate current build/architecture/validation documentation.
- Separate partial review fixtures from native dependency sources. Application behavior and the 0.21.3 executable are unchanged.

## 0.21.3

- Delegate window-state changes to Windows and avoid whole-application stylesheet resets.
- Use rounded themed text menus; correct Arabic installation-preview text and badge layout.
- Publish 68 sanitized English/Arabic, light/dark screenshots, including explicit installation simulations.

## 0.21.0–0.21.2

- Legacy scripts/CLI, index maintenance, drag/drop, independent zoom and project update channel.
- Embedded fonts/locales, RTL, developer card, comparison panels and paired heartbeat.
- Damaged-cache recovery and safer index writes. The temporary snapshot window animation introduced during development was removed in 0.21.3.

Earlier commits and release source archives preserve development history. See [GitHub Releases](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases).
