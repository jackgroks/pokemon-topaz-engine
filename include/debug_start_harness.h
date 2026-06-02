#ifndef GUARD_DEBUG_START_HARNESS_H
#define GUARD_DEBUG_START_HARNESS_H

// Boot callback for the build-flag-gated debug start harness (feat/debug-start-harness).
// Reached from CB2_InitTitleScreen when DEBUG_START_HARNESS is defined; stamps a fixed
// player identity and routes into a new game that warps straight to the Debug Arena.
// Declared unconditionally; only referenced (and only does anything) under the flag.
void CB2_DebugStartHarness(void);

#endif // GUARD_DEBUG_START_HARNESS_H
