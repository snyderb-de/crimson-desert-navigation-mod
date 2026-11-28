# Navigation TODOs

Current local build (November 28, 2026): 1.0.10-test1 is installed for the November 2026 game update (Steam build 26949954 / executable 1.0.0.3840) and prepared as release 1.0.10. The user confirms routes on both maps, route clearing on destination removal and arrival, and route hiding while a map location panel is shown, at 1920x1080; see TODO-007.

Earlier local build (November 10, 2026): 1.0.8-test3 is installed for game patch 2.04 and prepared as release 1.0.8. The user confirms routes on both maps at 1920x1080 and approved 3840x2160 with resolution-scaled route width; see TODO-005.

Earlier local build (September 12, 2026): 1.0.6-test1 is installed with automatic map class detection and no exact executable version/hash lock. Regression/native host checks and detection against the current executable pass; startup, automatic map discovery and routes on both maps are confirmed by the game log and the user's visual check. [Build and deployment](../outputs/local-test-1.0.6/START-HERE.md).

Prior gameplay validation: 1.0.5-test1 introduced the full-map native UI scaling/centering correction. Four live data comparisons passed before deployment; the user now reports the 4096x2160 full-map test looks good after relaunch. [User validation](../outputs/local-test-1.0.5/User-test-results.md). Only our add-on changed; all 979 other files are hash-identical. [Scaling evidence](../outputs/local-test-1.0.5/Resolution-evidence.md), [deployment](../outputs/local-test-1.0.5/deployment-verification.json). Earlier 1.0.4 user validation covers both maps at 1440p and route persistence through vendors, enemies and NPC interactions. Minimap turn lag remains TODO-003.

Release closeout: [1.0.6 upload bundle](../outputs/release-1.0.6/RELEASE-INDEX.md) supersedes the earlier 1.0.5 preparation; startup, automatic map discovery and routes on both maps are confirmed by the game log and the user's visual check. The description treats vendor/NPC fixes as complete for the tested interactions and retains temporary combat/other-interaction route hiding as a known issue with expected automatic recovery while the active destination remains set.

## TODO-007: November 2026 game update compatibility

Status: fixed in 1.0.10-test1 and confirmed in game on November 28, 2026 (Steam build 26949954 / executable 1.0.0.3840, Windows, 1920x1080). Version 1.0.9 showed no route and reported an invalid road count.

Causes, measured read-only: the road archive moved from format version 47 to 49. Version 49 adds one byte to each node record and a four-u32 trailer (edge count, node count, 60, 10425) before the `wagon` text. Counts are 10,424 links, 19,821 edges and 44,576 nodes; the loader builds 47,282 segments. The minimap destination icon collection capacity grew to 473 (49 rows), above the old plausibility bound; the destination row itself is unchanged. The minimap layout still selects the 2.04 profile. Version 1.0.10 selects the road record layout by measured version (46, 47 and 49) and, for an unmeasured version, accepts only the one layout whose every structural check passes. The capacity bound is looser than the row-count bound.

Also added at the user's request: the full-map route is hidden while a location information panel (FactionNodeInfo, KnowledgeInfo, WorldMapQuestInfoTip or WorldMapNpcInfoTip) is shown. The panels are resolved by exact named UI path and revalidated each frame; unreadable panels never hide the route. Confirmed in ReShade.log. Whether hovering a location (rather than selecting it) also hides the route is not separately checked.

Open checks: other resolutions and Linux/Proton on this update. [Build](../outputs/local-test-1.0.10/START-HERE.md).

## TODO-006: Dotted minimap dots vanish below 1080p at small widths

Status: fixed in code in 1.0.9-test1 and released as 1.0.9 (November 11, 2026); installed, not yet tested in game. Found by code audit before the 1.0.8 release; not reported in game. Route width scales by min(width/1920, height/1080), down to 0.5. Below 1080p, a Dotted-style width under about 1.5 (under 2 at 960x540 or smaller) gives a dot radius under 0.5, and ImGui draws nothing for that. Documented as a known issue in the 1.0.8 notes. Fix: `route_dot_radius` in `src/route_scale.hpp` keeps the dot radius at half the scaled width, with a 0.5 px minimum; the minimap edge test uses the same radius. Six new route scale checks cover the minimum, including width 1 at the smallest scale and the documented 960x540 case. [Build](../outputs/local-test-1.0.9/START-HERE.md).

## TODO-005: Game patch 2.04 compatibility

Status: fixed in 1.0.8-test2 and confirmed in game on November 10, 2026 (Steam build 26480954 / executable 1.0.0.3576, Windows, 1920x1080). Version 1.0.7 showed no route on either map and ReShade reported `Reader stopped after an internal error.`

Causes, all measured read-only: road archive format version 46 became 47; minimap root members moved by different amounts; the HUD rectangle moved to `MinimapDisplay`; the destination kind changed from 21 to 22, with a measured `0x23A` presentation icon in that category; UI element visibility flags moved from +0xB0 to +0xB8; and the full-map canvas/transform block moved to root +0xAC8. Version 1.0.8 accepts newer road versions on validated structure, selects minimap layout profiles by class identity, and widens the bounded full-map search. 1.0.8-test1 fixed the reader error but still read visibility at +0xB0 and drew nothing; test2 fixed that. The user confirms routes on both maps with test2, including full-map pan/zoom.

Open checks: other resolutions and Linux/Proton on 2.04, and route behavior for destinations on DLC islands. DLC road files are readable but contain no world-map road layer; new areas use the base road archive, which gained 662 nodes. 15 DLC island groups have no world-map road nodes, so routes there are expected to end at the nearest road point. [Review](../outputs/Update-2.04-compatibility-review.md), [build](../outputs/local-test-1.0.8/START-HERE.md).

## TODO-004: Game patch 2.03.00 compatibility report

Status: resolved in 1.0.7-test2 and verified in game. A Nexus user reported that game patch 2.03.00 broke mod version 1.0.6. The user then reproduced the failure locally on Steam build 25381195 / executable 1.0.0.2944: with an active navigation destination, no route appeared and ReShade reported `Reader stopped after an internal error.`

Read-only static inspection rules out the former version-lock failure: automatic RTTI detection succeeds against the new executable and resolves one identity for each required map class at new RVAs. The failure occurs earlier than live map discovery. The updated `0008/1.paz` retains format version 46 and begins with `worldmaproad`, but its top-level count changed from 3 to 4. The loader requires exactly 3 and throws `Unexpected road layer`; `ReaderService` converts that exception into the generic internal-error status.

A workspace-only copy changing that one count from 4 to 3 let the unchanged loader read 43,655 nodes and 46,338 segments and calculate a valid route, confirming the startup root cause. Version 1.0.7 replaces the exact total-count equality with a bounded 3..64 count while retaining the required format, `worldmaproad` identity, all record/bounds checks, and the `wagon` boundary. Tests cover legacy 3, observed 4, additive 5, out-of-range counts, and the wrong layer identity.

Installed 1.0.7-test1 then launched without a reader error, acquired the active navigation destination, calculated a route, and displayed it on the minimap. The full-screen map remained blank. Live inspection showed its object identity, visibility and layout were valid, but patch 2.03 moved the paired reference-canvas and cursor/world transform from offsets `+0xA58/+0xA78` to `+0xA68/+0xA88`. Version 1.0.7-test2 finds exactly one structurally valid pair inside a narrow bounded window and rejects missing, ambiguous, unstable, or implausible candidates. The full build and untouched archive probe pass; 10/10 read-only live samples validate both raw full-map and 1920x1080 display projection. The user then confirmed test2 works on the minimap and full-screen map, including full-map pan/zoom, with no ReShade error. [Candidate](../outputs/local-test-1.0.7/START-HERE.md), [investigation](../outputs/Update-2.03.00-compatibility-review.md).

## TODO-001: Route disappears after an activity, during nearby NPC speech, or on enemy aggro

Update November 28, 2026 (1.0.10-test1, Steam build 26949954 / executable 1.0.0.3840): removal and arrival pass in game. Three removals on the full map cleared the route within about one second each (ReShade.log); the user reports that reaching the destination also clears it (not captured in the log). The original activity/speech/combat trigger is still not reproduced.

Status: vendor/NPC interaction fixes are accepted for this release. The user clarifies that some interactions, including combat, may still temporarily hide the route; it should recover while the active navigation destination remains set. Failures to recover remain reportable. Earlier interaction validation was on 1.0.4 and the same recovery implementation is included in 1.0.5. Remaining activity/removal/replacement/arrival edge cases are not claimed universally verified and do not block this prepared upload.

Required behavior, clarified by the user: the active route should end only when the user removes the active navigation destination or reaches that actual destination. The user confirmed the game itself removes the destination on arrival. NPC speech, combat, activities, and temporary reader failures must preserve navigation intent. A new active destination replaces the route. User-placed map markers and the road-snapped route endpoint are not cancellation/arrival signals.

Reported triggers:

- Original report: after playing for a while and completing an archery competition, reopening the map no longer showed the route.
- Nexus downloader feedback relayed by the user on September 10, 2026: the route also disappears when nearby NPCs talk.
- Additional Nexus downloader feedback relayed the same day: the route disappears when enemies become aggroed on the player.

User clarification during investigation on September 10: the game's minimap stays visible while the route disappears, and the route can return after a while. Approximately 20-30 seconds was relayed for one person who waited; this is not a measured duration for every report. Full-screen map impact, exact versions/environments, timing relative to speech/combat ending, and recovery after archery remain unverified. Nearby NPC speech does not establish that the player entered an interactive dialogue. Whether reopening the map or setting a new active navigation destination restores the route is also unknown. These triggers are grouped under the same symptom; a shared cause is not established. User-placed map markers are distinct from the active destination.

Pre-fix investigation found that failed rediscovery could discard the previous map address and force a 30-second rescan wait even after that address recovered. Offline probes demonstrated 29 seconds of unnecessary waiting; an older local log showed approximately 31-second scan intervals without incident annotations. The candidate retains addresses for fully validated retries, runs scans separately from sampling, and preserves the destination/session through read failures. The initial speech/combat/activity trigger remains unknown.

The candidate compares semantic destination fields rather than whole animated icon blocks, makes distance-label data optional for map validity, and retains the last destination without an expiry timeout. A corroborated clear requires consistent empty collections/inactive label plus observed full-map removal or game-clear evidence near the actual destination. No present destination completes from proximity alone. UI identity changes and sample gaps invalidate clear evidence. These interpretations remain experimental; missed/false clears still need in-game testing. Details and limits: [1.0.3-test1 test guide](../outputs/local-test-1.0.3/START-HERE.md); [historical investigation](../outputs/TODO-001-investigation.md).

Validation: final full build passed, including 7 acquisition, 29 lifecycle, 18 reader integration, 9 background discovery, 16 target-reader, 14 map-reader cases, all prior suites including 3,970 resolution checks, native host checks, and three historical capture replays. Game closed at deployment; 979 other bin64 files hash-identical. No publication. Keep TODO-001 open until the trigger, removal, and arrival checks pass in game.

September 12 user validation: route stayed active during the tested vendor, enemy and NPC interactions at 2560x1440. These are positive in-game persistence results; detailed speech/aggro timing and session duration were not measured. Next: archery, explicit removal (including quick map closure), replacement and game removal on arrival, including an off-road destination. Capture reader/Display/Acquisition statuses and timestamps for any failure before restarting navigation.

## TODO-003: Minimap route lags when the player turns

Status: open; user-confirmed residual behavior in 1.0.4-test1 at 2560x1440. The path lags during turns and then catches up, while navigation remains active. Delay magnitude, camera-only versus player-turn behavior, frame timing and underlying cause are not measured. Related minimap drift was noted in earlier development; this report does not establish a new regression or the same root cause.

Track this separately from full-map resolution scaling (TODO-002) and route disappearance (TODO-001). Next investigation should compare the displayed terrain transform and route timing during controlled turns before applying smoothing, prediction or offsets. No runtime correction is claimed for this report.

Three TODOs remain open: TODO-001 for remaining destination lifecycle checks, TODO-003 for minimap turn lag, and TODO-004 for the confirmed patch 2.03.00 startup incompatibility. TODO-002 is resolved locally with the accepted validation scope; new display issues can be reported for follow-up.

## Planned routing and appearance features

The user requests routing to user-placed map markers soon, alongside pulse animation speed, pulse blur and route glow controls. Marker routing is a separate planned feature from the current active-navigation-destination route. These are not implemented or included in the 1.0.6 upload. Minimap drift tightening remains the current alignment follow-up under TODO-003. No delivery date is promised.

## Resolved: TODO-002: Full-screen map route misalignment at other resolutions

Status: resolved locally in 1.0.5-test1 on September 12, 2026, for the validated setup. The user accepts the completed resolution testing and wants other display configurations handled through bug reports. The 4096x2160 full-map test is user-validated after relaunch; earlier 1440p operation was user-validated on 1.0.4. Four live data comparisons and the synthetic resolution checks pass. Untested display layouts and the earlier Linux report are not claimed verified; further reports can reopen this issue with reproducible evidence. [Evidence](../outputs/local-test-1.0.5/Resolution-evidence.md).

Original report: the route did not align with roads on the full-screen map at these resolutions. The user clarified on September 10 that the earlier Linux line artifact belongs to this resolution issue; it is consolidated here, not tracked as a separate Linux bug.

Code inspection found that the full-map projection discarded its own canvas dimensions and the renderer applied the minimap canvas dimensions to both maps. Full-map drawing also required valid minimap clipping geometry. Synthetic mismatched-canvas tests reproduce incorrect 4K positions. Historical captures only establish matching 1920x1080 canvases. On September 12, a user-confirmed 2560x1440 session on game build 2850 exposed a 2560x1440 minimap canvas and a 1920x1080 full-map canvas. This directly confirms the cross-map mismatch in live data. After installing the compatible candidate, the user reported the test worked well and both maps work. This supports the correction at 1440p; it does not establish 4K success or perfect minimap alignment during turns.

The candidate carries each map's own canvas through its independent projection, converts to ReShade display coordinates once, and re-reads the full-map canvas/anchor/identity to reject changing snapshots. No resolution presets or graphics-setting extraction are required. Regression coverage includes a 480..4320-height sweep, different logical canvas sizes, native 4:3/16:10/ultrawide layouts, pan/zoom, resolution switches and minimap rotation. These are synthetic math checks, not verified in-game resolution support. The initial aspect guard incorrectly suppressed a valid centered reference at 4096x2160. Candidate 1.0.5 reads the native UI scale and actual body before applying that guard, validating the 128-pixel horizontal offset in this session. Physical-body/display mismatches still suppress changing layouts.

The user accepts the positive 4096x2160 visual result and four passing live data comparisons as sufficient to finish this resolution task. Additional configuration testing is not a closure requirement. Investigate further display issues when reported, using the resolution, overlay dimensions, game/add-on version and reproduction details. This acceptance decision does not turn untested configurations into verified support. [Recorded scope](../outputs/local-test-1.0.5/User-test-results.md).
