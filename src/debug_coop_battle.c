#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_partner.h"
#include "battle_setup.h"
#include "data.h"
#include "debug.h"
#include "debug_coop_battle.h"
#include "load_save.h"
#include "party_menu.h"
#include "pokemon.h"
#include "script.h"
#include "constants/battle.h"
#include "constants/battle_partner.h"
#include "constants/global.h"
#include "constants/opponents.h"

// Launch a player-controlled-partner co-op battle from a debug map script.
// Both flanks of the player side are human-driven (see battle_controllers.c).
// Doubles  (fullTeams == 0): player(3) + partner(3) vs two Half opponents (3+3).
// 12v12    (fullTeams == 1): player(6) + partner(6) vs two Full opponents (6+6).
// AreMultiPartiesFullTeams() auto-detects half/full from the opponents' multiTeamSize,
// which is why both opponents must be passed and flagged Half/Full in trainers.party.
void StartDebugCoopBattle(struct ScriptContext *ctx)
{
    u16 playerTrainerId = ScriptReadHalfword(ctx);
    u16 opponentAId     = ScriptReadHalfword(ctx);
    u16 opponentBId     = ScriptReadHalfword(ctx);
    u16 partnerId       = ScriptReadHalfword(ctx);
    u16 fullTeams       = ScriptReadHalfword(ctx);

    gIsDebugBattle = FALSE; // use real gTrainers[] lookups for our debug entries

    // Build the player's own party from scratch (the harness boots with no party).
    ZeroPlayerPartyMons();
    CreateNPCTrainerPartyFromTrainer(gParties[B_TRAINER_PLAYER],
                                     GetTrainerStructFromId(playerTrainerId),
                                     /*halfTeam:*/ (fullTeams == 0),
                                     BATTLE_TYPE_TRAINER);

    // Two AI opponents; their parties are built by the standard debug start path.
    TRAINER_BATTLE_PARAM.opponentA = opponentAId;
    TRAINER_BATTLE_PARAM.opponentB = opponentBId;

    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE
                     | BATTLE_TYPE_TWO_OPPONENTS
                     | BATTLE_TYPE_MULTI | BATTLE_TYPE_INGAME_PARTNER;

    // Register the player-controlled partner; FillPartnerParty scales 3 vs 6 via
    // AreMultiPartiesFullTeams(), which reads the opponents set just above.
    gPartnerTrainerId = TRAINER_PARTNER(partnerId);

    if (fullTeams == 0)
    {
        // Half teams: select the player's first 3 mons (frontier reduction path).
        // gSelectedOrderFromParty is MAX_FRONTIER_PARTY_SIZE (4) wide — never index >= 4.
        for (u32 i = 0; i < MULTI_PARTY_SIZE; i++)
        {
            gSelectedOrderFromParty[i] = i + 1;
            gSaveBlock2Ptr->frontier.selectedPartyMons[i] = i + 1;
        }
    }
    // Full teams: no frontier reduction; the 6-mon gParties[B_TRAINER_PLAYER] is used.
    // VERIFY in Phase 5 that the player actually fields all 6 in 12v12 (see Risk R1).

    FillPartnerParty(gPartnerTrainerId);

    gBattleEnvironment = BattleSetup_GetEnvironmentId();
    CalculateEnemyPartyCount();
    BattleSetup_StartTrainerBattle_Debug();
}
