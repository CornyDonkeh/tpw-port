# Completed mods: maintainer handoff

Source handoff for the ThemeParkWorldDecomp project. Fifth park and teleport pads are excluded entirely. This is a review package, not an official release or a claim of upstream acceptance.

The port base is `40be3179b3e33de0629af93e6194cbbe5227297a`. The port overlay is based on that revision, not current upstream main. Files changed by the teleport experiment are restored from the pre-teleport backup. The original development checkout and installed game are unchanged.

## Included mods

| Mod | Version | Changes saves | Behavior |
| --- | --- | --- | --- |
| Admission price guide | 0.1.2 | No | Shows the exact ideal admission range and typical-visitor Cheap, Reasonable, Expensive and Overpriced price bands below the gate ticket price. Values update with park attraction. Individual visitor judgments vary; this display does not alter the simulation. |
| Cheat menu (F10) | 0.2.0 | No | Press F10 in a park to browse Money, People, Park, Weather, Tickets and Events. Enable built-in cheat mode explicitly; opening the menu alone changes nothing. Placement cheats ask for a path or ride click. Escape or right-click cancels placement. The buttons use the original cheat actions and original save behavior. People also has Call 500 test visitors: queues up to 500 extra guests on the normal arrival vehicle, opens the park gates, and respects the offline 1,500-visitor limit. No staff are added. |
| Friendlier sideshows | 0.2.0 | Yes | Sideshow game appeal is independent of physical-ride thrill preference. Higher excitement improves attraction choice and adds a small universal enjoyment bonus. Sideshows do not cause ride-style excitement nausea or fear/boring rejection. Participation, worthwhile risk, mild six-point losses and current price/prize/odds checks remain. Other rides keep their normal rules. |
| Pinned guest inspector | 1.0.0 | No | Ctrl-click a visitor for live lower-right statistics and camera following. Ctrl+Shift-click pins statistics with the camera free. Ctrl-click the same visitor to close, or another to switch. Tracking ends when they leave. Display only; saves are unchanged. |
| Large crowds (10,000 visitors) | 0.1.0 | Yes | Raises the offline visitor ceiling from 1,500 to 10,000 for normal and test arrivals. Online behavior is unchanged. The shared entity table still limits visitors, staff and objects combined, and a small free-slot reserve is kept. Does not generate visitors automatically. |
| Live service counter (test display) | 0.1.0 | No | Temporarily replaces the customer-statistics row with Using now, for shops, toilets and sideshows. Counts occupied service slots, excluding the waiting queue; includes an exit awaiting release. Display only. Disable this mod and restart to restore the original figures. |
| Luxury spas | 1.2.0 | Yes | Four separate spas, available immediately. Twenty concurrent treatments. A completed paid visit clears hunger, thirst, toilet, nausea, litter and fatigue, maximizes happiness and doubles the remaining visit countdown. Spa saves require this content to remain enabled. Native painted materials cover a Jungle bathing pavilion, a Gothic stone spa with one centered gargoyle, three Space recovery pools on a shared deck, and an eleven-card Fantasy house. Saved spas refresh their appearance; the Jungle entrance moves to its matching right-hand doorway. |
| Parallel shops, toilets and sideshows | 0.4.0 | Yes | Replaces serial service scripts after their current users finish. Shops use a timed occupant pool; toilets use the super toilet pattern. Sideshows with compatible walk positions repeat them for extra guests, otherwise use hidden places. Occupants and timing use the normal saved script fields. Changes saved scripts; switching off prevents new conversions but does not undo scripts already saved. Rapid entrance skips redundant queue walking for shops, toilets and non-three-position sideshows. Existing parks honor zero-cost research for their native restaurant and super toilet. Restaurants provide an 80-point bathroom break. Preserves native sideshow visual setup and outcome animations; the six three-position games use their original scripts. Coasters stay new for 730 days; other attractions for 150 days. Appeal fades smoothly to 80% of new strength; external arrival draw is boosted. Visitor windows last 10-20 minutes and renew for happy guests with cash; expired countdowns stay at zero. Very unhappy visitors and closed parks still cause departure. |
| Patrol manager | 0.1.2 | No | Manage numbered patrol rectangles and individual janitors, mechanics, security and entertainers from the map. A assigns staff, N starts a new zone, and Tab or Shift+Tab cycles the entire job list across pages. Double-click a worker to open their normal staff panel. |
| One-click staff firing | 0.1.0 | No | Click the original fire icon beside a worker to dismiss them immediately without confirmation. Covers all five staff jobs and keeps the list open. Normal final wages still apply. |
| Refresh saved shop capacities | 0.1.0 | Yes | When a saved park loads, raises existing shops, toilets and sideshows to their current SAM initial capacity. Other rides and all prices, prizes, odds, guests and staff assignments are kept. Never reduces capacity. Save normally to retain the new capacities. |
| Unlimited staff hiring | 0.1.0 | No | Hire janitors, mechanics, security guards, entertainers and researchers beyond the original per-job caps. Candidates still replenish normally. The shared game entity pool, wages and normal staff behavior still apply. Disabling the mod keeps existing employees but restores the original hiring caps. |

## Integration

Gameplay mods belong in https://github.com/ThemeParkWorldDecomp/tpw-mods per the project's contribution guide. Each mod needs a separate pull request. The companion hook changes are supplied for the maintainer's review in tpw-port; this aggregate handoff is not a single ready-to-merge pull request.

`mods-overlay/` contains the new mod folders and combined mods.cmake. It does not include the existing upstream mod folders. Merge its CMake additions into tpw-mods rather than replacing newer upstream registrations.

`port-hooks.patch` contains the matching engine and launcher changes against the base above. `port-overlay/` supplies the same changed files. Review and rebase the patch before integration into newer main. Do not move tpw-port's submodule pointers in a contributor PR. Build the port with `-DTPW_MODS_DIR=<your tpw-mods checkout>`.

Tests in each mod folder and `standalone-tests/` are included as source. Some standalone fixtures use the original development folder layout and need paths adjusted when moving into upstream test targets. They are maintainer aids, not runtime files.

## Validation status

The user has identified fifth park and teleport as untested and deferred. This handoff does not claim fresh all-edition playtests. Existing local build logs and prior tests are not substitutes for testing this exported snapshot. Before code PRs, run the project's required verifier and playtest for US, European and Gold and include their exact result lines. Follow the current contribution guides. Review mod-off behavior and save compatibility for each mod.

No retail game assets, saves, disc images, compiled binaries or local data locations are included. Spa visuals are generated by the supplied source code.
