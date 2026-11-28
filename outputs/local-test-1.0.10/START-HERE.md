# Crimson Navigation 1.0.10-test1 - November 2026 update compatibility

Built and installed November 28, 2026 for Steam build 26949954 / executable 1.0.0.3840. Checked in game at 1920x1080. Released as [1.0.10](../release-1.0.10/RELEASE-INDEX.md).

## Changes

Fixes [TODO-007](../../docs/known-issues.md). Road archive format version 49 adds one byte per node record and a count trailer; the loader selects the layout by measured version. The minimap destination icon collection capacity grew to 473 and has a separate plausibility bound. The full-map route is hidden while a map location information panel is shown.

The add-on's embedded description calls the road format "patch 2.05 road format (version 49)". The update's official patch number was not checked; these records identify it by Steam build and executable version.

## Build

| Build | SHA256 | Result |
|---|---|---|
| 1.0.10-test1 | `BBF707AA0E517F282DC06ED23C56F768BB19A3416A69DA26ADEFC0E2976DE82B` | Offline checks pass; installed; checked in game; release binary |

`build/CrimsonNavigationLab.addon64` (ignored by Git). MSVC builds are not byte-reproducible, so a rebuild gives a different hash.

## Verification

- Complete regression suite passes, including 19 road format, 16 target-reader and 12 world map panel checks, and the native host check.
- Installed after the game closed. The installed add-on matched the 1.0.9 release binary, which is backed up under `backup/`. Installed and candidate SHA256 match; all 979 other `bin64` files kept their path, size and modification time (`deployment-verification-1.0.10-test1.json`).
- In game: routes on both maps; `Route hidden while a map location panel is open.` and three removal clears in `game-log-1.0.10-test1.txt`. The user reports the arrival clear works; it is not in the log.
- Untested: other resolutions, Linux/Proton, hover versus selection for the panel hiding.

No original game file, archive, executable, save, setting, Steam configuration, ReShade file or third-party mod file was changed.
