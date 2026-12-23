SilphCo_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SilphCo_1F_OnTransition
	.byte 0

SilphCo_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SILPH_CO_1F
	call_if_eq VAR_MAP_SCENE_SILPH_CO_7F, 1, SilphCo_1F_EventScript_HideAl
	end

SilphCo_1F_EventScript_HideAl::
	setflag FLAG_HIDE_FOUNDRY_LOBBY_AL
	return

@  T-749: AL says the floor's line once, in passing, and goes up ahead of you.
SilphCo_1F_EventScript_Al::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SilphCo_1F_Text_AlFloor
	closemessage
	applymovement LOCALID_FOUNDRY_LOBBY_AL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FOUNDRY_LOBBY_AL
	waitse
	release
	end

SilphCo_1F_EventScript_Receptionist::
	msgbox SilphCo_1F_Text_WelcomePresidentInBoardroom, MSGBOX_NPC
	end

SilphCo_1F_EventScript_FloorSign::
	msgbox SilphCo_1F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_1F_EventScript_Engraving::
	msgbox SilphCo_1F_Text_Engraving, MSGBOX_SIGN
	end
