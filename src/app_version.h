#ifndef SDIO_APP_VERSION_H
#define SDIO_APP_VERSION_H
// The one version the program reports. tests/test_interface_wiring.py keeps it
// equal to VERSION.txt, resources.rc and app.manifest.
#define SDIO_APP_VERSION "0.23.13"
// 1 while the published builds are GitHub prereleases: a Beta is offered newer
// Betas and stable releases. A stable build (0) is offered stable releases only.
#define SDIO_APP_BETA 1
#endif
