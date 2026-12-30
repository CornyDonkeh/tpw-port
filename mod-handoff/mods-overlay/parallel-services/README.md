# Parallel service and independent sideshow appeal

Enabled in your modded US PC launcher: **Parallel shops, toilets and sideshows**, **Refresh saved shop capacities**, and **Friendlier sideshows 0.2.0**.

## What changes

- Shops: up to 10 simultaneous service slots. The service timer is 1 second, rather than serially waiting for the previous customer to leave.
- Toilets: up to 6 simultaneous users, using the super toilet's existing timed-occupant mechanism, with a 4-second service timer.
- Sideshows: up to 12 users, with a 6-second game timer plus entry/exit walking. Existing compatible walking/sitting positions are reused, so several visitors can overlap at each position. Model-bound games without safe plain sprite walk positions use hidden slots. Their model can still show only its original players; this is not a promise of twelve visible bodies on every model.

These are actual occupant pools in the attraction script, not just a larger capacity number. Regular admission walking and the single output handshake remain, but admission is no longer held until the previous customer's transaction and exit complete. Purchases, food/drink relief, toilet relief, prizes, odds and visitor happiness still go through the normal UseObject/ExitRide code, once per completed visit. Payout economics remain unchanged.


Changes saved scripts. Back up saves before enabling. GPL-3.0-or-later.
