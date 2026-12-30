# Unlimited staff hiring

Removes the per-job hiring caps for janitors, mechanics, security, entertainers and researchers. Turn it on in the launcher Mods list. The available-candidate list still refills normally; its 32 slots are candidates, not a cap on hired workers. No staff data layout or save format changes. Existing workers remain if the mod is switched off. The shared game entity capacity still applies, so this removes hiring caps rather than providing infinite engine resources.

The original name generator has 35 names per job and bounds its collision retries; repeated names at high staffing levels are normal and do not stop hiring.

Tests execute the production CountStaffTypes function with the hook off and on, at every original job cap and with 500 workers per job.
