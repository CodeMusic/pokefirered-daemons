PalletTown_PlayersHouse_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_PlayersHouse_2F_OnWarp
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_EventScript_SetRespawn
	end

PalletTown_PlayersHouse_2F_EventScript_SetRespawn::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	return

PalletTown_PlayersHouse_2F_OnWarp::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_FirstWarpIn
	.2byte 0

PalletTown_PlayersHouse_2F_FirstWarpIn::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	end

@ T-90: the old console is a code terminal. Lore and cosmetic only.
PalletTown_PlayersHouse_2F_EventScript_NES::
	goto_if_questlog EventScript_ReleaseEnd
	lockall
	msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES
@ T-622 (the user, 2026-12-07: "Yes, put them in"): the console is a DAEMICOM, its four books beside it. B or LEAVE IT
@ leaves; a book closed comes back to the choice.
PalletTown_PlayersHouse_2F_EventScript_NESChoose::
	message PalletTown_PlayersHouse_2F_Text_DaemicomBooks
	waitmessage
	multichoice 0, 0, MULTICHOICE_DAEMICOM, FALSE
	closemessage
	switch VAR_RESULT
	case 0, PalletTown_PlayersHouse_2F_EventScript_NESCode
	case 1, PalletTown_PlayersHouse_2F_EventScript_NESBook
	case 2, PalletTown_PlayersHouse_2F_EventScript_NESBook
	case 3, PalletTown_PlayersHouse_2F_EventScript_NESBook
	case 4, PalletTown_PlayersHouse_2F_EventScript_NESBook
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_NESBook::
	copyvar VAR_0x8004, VAR_RESULT
	subvar VAR_0x8004, 1
	fadescreen FADE_TO_BLACK
	special Daemicom_OpenBook
	waitstate
	goto PalletTown_PlayersHouse_2F_EventScript_NESChoose

PalletTown_PlayersHouse_2F_EventScript_NESCode::
	fadescreen FADE_TO_BLACK
	special Terminal_OpenCodeScreen
	waitstate
	special Terminal_CheckCode
	switch VAR_RESULT
	case 1, PalletTown_PlayersHouse_2F_EventScript_CodeHelp
	case 2, PalletTown_PlayersHouse_2F_EventScript_CodeTune
	case 3, PalletTown_PlayersHouse_2F_EventScript_CodeTime
	case 4, PalletTown_PlayersHouse_2F_EventScript_CodeMom
	case 5, PalletTown_PlayersHouse_2F_EventScript_CodeStars
	case 6, PalletTown_PlayersHouse_2F_EventScript_CodeLog
	case 255, PalletTown_PlayersHouse_2F_EventScript_NESEnd
	msgbox PalletTown_PlayersHouse_2F_Text_CodeUnknown
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_NESEnd::
	releaseall
	end

@ T-264: never the same riddle twice running.
PalletTown_PlayersHouse_2F_EventScript_CodeHelp::
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, VAR_TERMINAL_LAST_HELP
	special Terminal_RandomNoRepeat
	switch VAR_RESULT
	case 0, PalletTown_PlayersHouse_2F_EventScript_RiddleTune
	case 1, PalletTown_PlayersHouse_2F_EventScript_RiddleTime
	case 2, PalletTown_PlayersHouse_2F_EventScript_RiddleMom
	case 3, PalletTown_PlayersHouse_2F_EventScript_RiddleStars
	msgbox PalletTown_PlayersHouse_2F_Text_RiddleLog
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_RiddleTune::
	msgbox PalletTown_PlayersHouse_2F_Text_RiddleTune
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_RiddleTime::
	msgbox PalletTown_PlayersHouse_2F_Text_RiddleTime
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_RiddleMom::
	msgbox PalletTown_PlayersHouse_2F_Text_RiddleMom
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_RiddleStars::
	msgbox PalletTown_PlayersHouse_2F_Text_RiddleStars
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

@ T-274: the day's note first, then the song.
PalletTown_PlayersHouse_2F_EventScript_CodeTune::
	special Terminal_PlayDayNote
	waitse
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, VAR_TERMINAL_LAST_TUNE
	special Terminal_RandomNoRepeat
	switch VAR_RESULT
	case 0, PalletTown_PlayersHouse_2F_EventScript_TunePewter
	case 1, PalletTown_PlayersHouse_2F_EventScript_TuneVermilion
	playbgm MUS_CELADON, 0
	goto PalletTown_PlayersHouse_2F_EventScript_TunePlays

PalletTown_PlayersHouse_2F_EventScript_TunePewter::
	playbgm MUS_SLATE, 0
	goto PalletTown_PlayersHouse_2F_EventScript_TunePlays

PalletTown_PlayersHouse_2F_EventScript_TuneVermilion::
	playbgm MUS_VERMILLION, 0
	goto PalletTown_PlayersHouse_2F_EventScript_TunePlays

PalletTown_PlayersHouse_2F_EventScript_TunePlays::
	msgbox PalletTown_PlayersHouse_2F_Text_CodeTune
	fadedefaultbgm
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_CodeTime::
	special Terminal_BufferPlayTime
	goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_EventScript_CodeTimeClock
	msgbox PalletTown_PlayersHouse_2F_Text_CodeTime
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

@ T-265: the cartridge has a clock.
PalletTown_PlayersHouse_2F_EventScript_CodeTimeClock::
	msgbox PalletTown_PlayersHouse_2F_Text_CodeTimeClock
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_CodeMom::
	msgbox PalletTown_PlayersHouse_2F_Text_CodeMom
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_CodeStars::
	msgbox PalletTown_PlayersHouse_2F_Text_CodeStars
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

PalletTown_PlayersHouse_2F_EventScript_CodeLog::
	msgbox PalletTown_PlayersHouse_2F_Text_CodeLog
	goto PalletTown_PlayersHouse_2F_EventScript_NESEnd

@  T-323 (the user, 2026-10-01): the poster is a map with writing on it -- the first sign in the game, so it may say
@  more plainly than any later one that everything here means more than it looks. It sparkles until read (reveal.c).
PalletTown_PlayersHouse_2F_EventScript_Sign::
	setflag FLAG_POSTER_READ
	msgbox PalletTown_PlayersHouse_2F_Text_PressLRForHelp, MSGBOX_SIGN
	end

@  T-533 (the user, 2026-11-10; bible 9.35): THE ORIGIN OF A DAEMON is between the DAEMON books on the bedroom shelf,
@  read from either of its two cells -- an event on the cell outranks the shelf's own "crammed full of DAEMON books".
@  Once it is taken, the gap. Its sections come back over the game (book_reader.c Origin_OpenSections). DRAFT.
PalletTown_PlayersHouse_2F_EventScript_OriginBook::
	goto_if_questlog EventScript_ReleaseEnd
	goto_if_set FLAG_GOT_ORIGIN_BOOK, PalletTown_PlayersHouse_2F_EventScript_OriginGap
	lockall
	msgbox PalletTown_PlayersHouse_2F_Text_OriginOnTheShelf
	giveitem ITEM_ORIGIN_BOOK
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull   @ no room: it stays on the shelf for later
	setflag FLAG_GOT_ORIGIN_BOOK
	releaseall
	end

PalletTown_PlayersHouse_2F_EventScript_OriginGap::
	msgbox PalletTown_PlayersHouse_2F_Text_OriginGap, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_EventScript_PC::
	goto_if_questlog EventScript_ReleaseEnd
	lockall
	setvar VAR_0x8004, HELPCONTEXT_BEDROOM_PC
	special Script_SetHelpContext
	setvar VAR_0x8004, 1
	special AnimatePcTurnOn
	playse SE_PC_ON
	msgbox Text_PlayerBootedUpPC
	special BedroomPC
	waitstate
	special SetHelpContextForMap
	releaseall
	end

EventScript_PalletTown_PlayersHouse_2F_ShutDownPC::
	setvar VAR_0x8004, 1
	playse SE_PC_OFF
	special AnimatePcTurnOff
	special SetHelpContextForMap
	releaseall
	end
