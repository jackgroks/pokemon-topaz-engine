#ifndef GUARD_DEBUG_COOP_BATTLE_H
#define GUARD_DEBUG_COOP_BATTLE_H

#include "script.h"

// callnative target. Inline script args (all u16, in order):
//   playerTrainerId, opponentAId, opponentBId, partnerId, fullTeams (0/1)
void StartDebugCoopBattle(struct ScriptContext *ctx);

#endif // GUARD_DEBUG_COOP_BATTLE_H
