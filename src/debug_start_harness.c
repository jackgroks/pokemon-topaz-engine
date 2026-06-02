#include "global.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "debug_start_harness.h"

// Build-flag-gated debug start harness (feat/debug-start-harness).
//
// When the engine is built with `make ... DEBUG_HARNESS=1` (which defines
// DEBUG_START_HARNESS), the boot flow skips the intro and title screen and lands
// straight on the Debug Arena with a clean save and no party. A normal build never
// defines the flag, so this whole translation unit compiles to nothing.
//
// Two cooperating edits elsewhere complete the bypass, both gated on the same flag:
//   - src/new_game.c  : NewGameInitData() warps to MAP_DEBUG_ARENA instead of the truck.
//   - src/overworld.c : CB2_NewGame uses a plain warp-in fade instead of the truck exit.
#if defined(DEBUG_START_HARNESS)

// Fixed identity, so the harness can skip the naming/gender screens entirely.
static const u8 sText_DebugPlayerName[] = _("TOPAZ");

// Reached (via CB2_InitTitleScreen) right after the copyright screen. Mirrors
// quickstart's skip-to-new-game: stamp a fixed name/gender, reset graphics/tasks,
// then hand off to CB2_NewGame. CB2_NewGame -> NewGameInitData zeroes the party
// ("no team") and, under the flag, warps to the Debug Arena. Runs once: it swaps
// the main callback before returning.
void CB2_DebugStartHarness(void)
{
    gSaveBlock2Ptr->playerGender = MALE;
    StringCopy_PlayerName(gSaveBlock2Ptr->playerName, sText_DebugPlayerName);
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    SetMainCallback2(CB2_NewGame);
}

#endif // DEBUG_START_HARNESS
