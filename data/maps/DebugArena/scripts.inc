DebugArena_MapScripts::
	.byte 0

DebugArena_EventScript_CoopDoubles::
	lock
	faceplayer
	msgbox DebugArena_Text_CoopDoubles, MSGBOX_NPC
	callnative StartDebugCoopBattle
	.2byte TRAINER_DEBUG_COOP_PLAYER
	.2byte TRAINER_DEBUG_COOP_OPP_HALF_A
	.2byte TRAINER_DEBUG_COOP_OPP_HALF_B
	.2byte PARTNER_PLAYER_CONTROLLED
	.2byte 0
	release
	end

DebugArena_EventScript_Coop12v12::
	lock
	faceplayer
	msgbox DebugArena_Text_Coop12v12, MSGBOX_NPC
	callnative StartDebugCoopBattle
	.2byte TRAINER_DEBUG_COOP_PLAYER
	.2byte TRAINER_DEBUG_COOP_OPP_FULL_A
	.2byte TRAINER_DEBUG_COOP_OPP_FULL_B
	.2byte PARTNER_PLAYER_CONTROLLED_FULL
	.2byte 1
	release
	end

DebugArena_Text_CoopDoubles:
	.string "Co-op DOUBLES test.\n"
	.string "You pilot both flanks!$"

DebugArena_Text_Coop12v12:
	.string "Co-op 12v12 test.\n"
	.string "You pilot both flanks!$"
