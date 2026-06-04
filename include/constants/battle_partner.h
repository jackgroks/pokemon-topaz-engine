
#ifndef GUARD_CONSTANTS_BATTLE_PARTNERS_H
#define GUARD_CONSTANTS_BATTLE_PARTNERS_H

#define PARTNER_NONE 0
#define PARTNER_STEVEN 1
#define PARTNER_PLAYER_CONTROLLED 2
#define PARTNER_PLAYER_CONTROLLED_FULL 3
#define PARTNER_COUNT 4

// PARTNER_PLAYER_CONTROLLED(_FULL) route the partner battler (slot 2) to the
// human player instead of partner-AI (see battle_controllers.c). The _FULL
// variant carries a 6-mon team for 12v12; the plain one is a 3-mon doubles team.
//
// NOTE: this macro expands TRAINER_PARTNER(), which lives in constants/opponents.h.
// Any .c that uses IsPlayerControlledPartner() must also #include
// "constants/opponents.h".
#define IsPlayerControlledPartner(partnerTrainerId)                          \
    ((partnerTrainerId) == TRAINER_PARTNER(PARTNER_PLAYER_CONTROLLED)        \
     || (partnerTrainerId) == TRAINER_PARTNER(PARTNER_PLAYER_CONTROLLED_FULL))

#endif  // GUARD_CONSTANTS_BATTLE_PARTNERS_H
