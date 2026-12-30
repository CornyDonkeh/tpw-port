# Cheat menu (F10)

Press F10 in a park to open or close the menu. Escape also closes it. Tabs group the original cheats into Money, People, Park, Weather, Tickets and Events.

Opening the menu does not enable cheats. The Enable built-in cheats button uses CCheat::SetCheatStatus, without changing the park name or adding the keyboard activation shortcut's extra $1. The mode follows the original park-save behavior. Golden ticket buttons retain the original ability to work without cheat mode.

Placement actions close the menu and show an on-screen prompt. Click a path for people/staff/litter/vomit or a ride for a breakdown. Invalid targets do nothing and keep the prompt active. Escape or right-click cancels. A selected staff member or scenery cannot be cast as a ride. Left/right releases used for targeting are consumed so the same click does not also perform a normal park action.

All 41 functional entries in gKeyEntriesCheat are included; action 40, the empty ride-worn cheat, is omitted. Actions are dispatched through their original table entries. Loan approval, already-earned tickets, closed-gate guest behavior, wages, save behavior and weather follow the built-in handlers. Events close the menu before running because a sequence may replace the park UI.

Tests compile the actual menu implementation with deterministic native-window fixtures. They cover optional mod behavior, F10 scope/held-key behavior, contained layout, all six tabs and 41 IDs, activation gating, ticket exceptions, target validation/cancellation, transition cleanup and park teardown. In-game visual validation is still needed on Windows.
