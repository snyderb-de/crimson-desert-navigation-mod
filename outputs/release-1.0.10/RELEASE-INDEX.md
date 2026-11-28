# Crimson Navigation 1.0.10

Replacement for 1.0.9, for the November 2026 game update (executable 1.0.0.3840 / Steam build 26949954). Internal version: 1.0.10-test1. It fixes the invalid road count error from that update and hides the full-map route while a map location's details are shown. No upload or page edit has been performed.

Final ZIP: see `package-verification.json` for the SHA256 and size. It contains only the add-on, README, changelog and third-party notices.

Verified:

- The packaged add-on is the exact installed 1.0.10-test1 binary, SHA256 `BBF707AA0E517F282DC06ED23C56F768BB19A3416A69DA26ADEFC0E2976DE82B`. It was installed after the game closed. The 1.0.9 add-on is backed up, and all 979 other `bin64` files are unchanged (`local-test-1.0.10/deployment-verification-1.0.10-test1.json`).
- In game at 1920x1080 on this update: routes on the minimap and full-screen map; the route hides while a location panel is shown (ReShade.log); the route clears when the destination is removed on the full map (three clears in ReShade.log) and when it is reached (user report; not captured in the log).
- ZIP CRC, four-file allowlist, staged-file identity, x64 PE, AddonInit/AddonUninit exports, no BCrypt import, complete ReShade/ImGui notices and BBCode balance pass. The seven earlier gallery images are unchanged.
- Full regression suite, including 19 road format, 16 target-reader and 12 world map panel checks, and the native host check pass.

Not verified: other resolutions and aspect ratios on this update, Linux/Proton, the Dotted style below 1080p, routes to destinations on DLC islands, and whether hovering a location (rather than selecting it) also hides the route.

- [Main ZIP to upload](Crimson-Navigation-1.0.10.zip)
- [Upload steps](NEXUS-UPLOAD-NOTES.md)
- [Nexus description - copy-ready BBCode](NEXUS-DESCRIPTION-BBCODE.txt)
- [Nexus description - readable preview](NEXUS-DESCRIPTION.md)
- [Changelog](NEXUS-CHANGELOG.txt)
- [Installation and operation](package/README.txt)
- [Existing gallery images and captions](screenshots/GALLERY.md)
- [Verification](package-verification.json)
- [Policy and license review](POLICY-AND-LICENSE-REVIEW.md)
- [Build notes](../local-test-1.0.10/START-HERE.md)
