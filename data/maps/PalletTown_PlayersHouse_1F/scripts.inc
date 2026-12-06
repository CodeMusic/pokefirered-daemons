PalletTown_PlayersHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_1F_OnTransition
	.byte 0

@  T-256: MOM AND DAD are at the table until one of them has given you the RUNNING SHOES; after that they move about
@  the room like people who live here.
PalletTown_PlayersHouse_1F_OnTransition::
	call_if_set FLAG_SYS_B_DASH, PalletTown_PlayersHouse_1F_EventScript_ParentsWander
	end

PalletTown_PlayersHouse_1F_EventScript_ParentsWander::
	setobjectmovementtype LOCALID_MOM, MOVEMENT_TYPE_WANDER_AROUND
	setobjectmovementtype LOCALID_DAD, MOVEMENT_TYPE_WANDER_AROUND
	return

PalletTown_PlayersHouse_1F_EventScript_Mom::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_B_DASH, PalletTown_PlayersHouse_1F_EventScript_MomGiveRunningShoes
	goto_if_set FLAG_BEAT_RIVAL_IN_OAKS_LAB, PalletTown_PlayersHouse_1F_EventScript_MomHeal
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale
	closemessage
	applymovement LOCALID_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale::
	msgbox PalletTown_PlayersHouse_1F_Text_AllBoysLeaveOakLookingForYou
	return

PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_AllGirlsLeaveOakLookingForYou
	return

@ T-67: the RUNNING SHOES are Mom's to give, not an aide's in Pewter.
PalletTown_PlayersHouse_1F_EventScript_MomGiveRunningShoes::
	msgbox PalletTown_PlayersHouse_1F_Text_MomTakeTheseShoes
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_OBTAIN_KEY_ITEM
	message PalletTown_PlayersHouse_1F_Text_ReceivedRunningShoesFromMom
	waitmessage
	waitfanfare
	setflag FLAG_SYS_B_DASH
	special DaemonsRepaintPlayerShoes   @ T-256: MOM's, yellow with black trim
	call EventScript_RestorePrevTextColor
	msgbox PalletTown_PlayersHouse_1F_Text_ExplainRunningShoes
	closemessage
	applymovement LOCALID_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@  T-256: DAD. Whichever parent you go to first gives you THEIR shoes, and after that they are simply your shoes --
@  the choice shows only in them. His lines are DRAFT.
PalletTown_PlayersHouse_1F_EventScript_Dad::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_B_DASH, PalletTown_PlayersHouse_1F_EventScript_DadGiveRunningShoes
	@  T-313, DRAFT: the user's father signs DR HICKS, and it reads like a title. One time in two he says so.
	random 2
	goto_if_eq VAR_RESULT, 1, PalletTown_PlayersHouse_1F_EventScript_DadTheInitials
	msgbox PalletTown_PlayersHouse_1F_Text_DadQuieter
	closemessage
	applymovement LOCALID_DAD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_DadTheInitials::
	msgbox PalletTown_PlayersHouse_1F_Text_DadTheInitials
	closemessage
	applymovement LOCALID_DAD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_DadGiveRunningShoes::
	msgbox PalletTown_PlayersHouse_1F_Text_DadTakeTheseShoes
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_OBTAIN_KEY_ITEM
	message PalletTown_PlayersHouse_1F_Text_ReceivedRunningShoesFromDad
	waitmessage
	waitfanfare
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SHOES_FROM_DAD
	special DaemonsRepaintPlayerShoes   @ T-256: DAD's, black with red trim
	call EventScript_RestorePrevTextColor
	msgbox PalletTown_PlayersHouse_1F_Text_DadExplainRunningShoes
	closemessage
	applymovement LOCALID_DAD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomHeal::
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest
	closemessage
	call EventScript_OutOfCenterPartyHeal
	setvar VAR_0x8006, GIVER_MOM   @ T-416: NEST DAY's gift, kept for you
	call EventScript_HolidayGifts
	call_if_set FLAG_LIONESS_LETTER_SENT, PalletTown_PlayersHouse_1F_EventScript_MomLetterReply   @ T-494
	call_if_unset FLAG_ORIGIN_MOM_SAID, PalletTown_PlayersHouse_1F_EventScript_MomTheOldBook   @ T-533
@  T-326 (the user, 2026-10-01): home after the eighth MARK, she asks how it looks now; holding the ticket, the ship;
@  the first time home after the lab, her own years at sea -- then the old line.
@  T-504 (the user, 2026-10-31): the ship line only while the ship is in port; once it has sailed, the first visit she
@  says DAVID called (once), then the rest as before.
	goto_if_ge VAR_MAP_SCENE_VERMILION_CITY, 2, PalletTown_PlayersHouse_1F_EventScript_MomDavidCalled
PalletTown_PlayersHouse_1F_EventScript_MomAsBefore::
	goto_if_set FLAG_BADGE08_GET, PalletTown_PlayersHouse_1F_EventScript_MomHowDoesItLook
	goto_if_ge VAR_MAP_SCENE_VERMILION_CITY, 2, PalletTown_PlayersHouse_1F_EventScript_MomShipSailed
	goto_if_set FLAG_GOT_SS_TICKET, PalletTown_PlayersHouse_1F_EventScript_MomTheShip
PalletTown_PlayersHouse_1F_EventScript_MomShipSailed::
	goto_if_unset FLAG_MOM_SAW_YOU_OFF, PalletTown_PlayersHouse_1F_EventScript_MomYearsAtSea
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
	release
	end

@  T-504, DRAFT: DAVID asked the player to call MOM for him (SSAnne_CaptainsOffice); he called her himself.
PalletTown_PlayersHouse_1F_EventScript_MomDavidCalled::
	goto_if_set FLAG_MOM_SAID_DAVID_CALLED, PalletTown_PlayersHouse_1F_EventScript_MomAsBefore
	setflag FLAG_MOM_SAID_DAVID_CALLED
	msgbox PalletTown_PlayersHouse_1F_Text_MomDavidCalled
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomYearsAtSea::
	setflag FLAG_MOM_SAW_YOU_OFF
	msgbox PalletTown_PlayersHouse_1F_Text_MomYearsAtSea
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomHowDoesItLook::
	msgbox PalletTown_PlayersHouse_1F_Text_MomHowDoesItLook
	release
	end

@  T-533 (the user, 2026-11-10), DRAFT: once, the first visit home after the lab with THE ORIGIN OF A DAEMON held --
@  after the heal (and after the S.S. ANNE's card, which is a whole visit), before her own lines, which go on as they did.
PalletTown_PlayersHouse_1F_EventScript_MomTheOldBook::
	goto_if_unset FLAG_GOT_ORIGIN_BOOK, PalletTown_PlayersHouse_1F_EventScript_MomTheOldBookNone
	setflag FLAG_ORIGIN_MOM_SAID
	msgbox PalletTown_PlayersHouse_1F_Text_MomTheOldBook
PalletTown_PlayersHouse_1F_EventScript_MomTheOldBookNone::
	return

@  T-313, DRAFT: MOM plans cruises for a living (the user's mother, a cruise specialist), and the ship's captain is
@  the player's brother. Only once the player holds a ticket for it.
PalletTown_PlayersHouse_1F_EventScript_MomTheShip::
	msgbox PalletTown_PlayersHouse_1F_Text_MomTheShip
	call_if_set FLAG_GOT_SUBTLE_LAYER, PalletTown_PlayersHouse_1F_EventScript_UnderTheShip
	release
	end

@  T-459 D: words under words -- once THE SUBTLE LAYER is held, what is meant under what is said, in the book's purple.
@  The user chose the line, 2026-10-28.
PalletTown_PlayersHouse_1F_EventScript_UnderTheShip::
	msgbox PalletTown_PlayersHouse_1F_Text_UnderTheShip
	return

@  T-313, DRAFT: the player's brother is never home -- the house is full -- so he is a note on the wall.
PalletTown_PlayersHouse_1F_EventScript_DavidsNote::
	msgbox PalletTown_PlayersHouse_1F_Text_DavidsNote, MSGBOX_SIGN
	end

@ Displays special text if interacted with from side or back (which are normally inaccessible)
PalletTown_PlayersHouse_1F_EventScript_TV::
	lockall
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_PlayersHouse_1F_EventScript_TVScreen
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreen::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreenMale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad
	return

PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad
	return

@  T-494 (DRAFT): the letter posted from the S.S. ANNE has arrived, and its answer comes here -- once, after the ship has
@  sailed (VAR_MAP_SCENE_VERMILION_CITY 3), and that visit is only the card. Nothing is said about who sent it.
PalletTown_PlayersHouse_1F_EventScript_MomLetterReply::
	goto_if_set FLAG_LIONESS_REPLY_GIVEN, PalletTown_PlayersHouse_1F_EventScript_MomLetterReplyNone
	goto_if_lt VAR_MAP_SCENE_VERMILION_CITY, 3, PalletTown_PlayersHouse_1F_EventScript_MomLetterReplyNone
	setflag FLAG_LIONESS_REPLY_GIVEN
	msgbox PalletTown_PlayersHouse_1F_Text_MomSomethingCame
	textcolor NPC_TEXT_COLOR_NEUTRAL
	msgbox PalletTown_PlayersHouse_1F_Text_TheReply
	call EventScript_NotebookCopied   @ T-515: into LOOSE PAGES, beside CORRESPONDENCE 7 (its flag is the card's own);
	call EventScript_RestorePrevTextColor   @ in the card's neutral colour, not MOM's
	release   @ the card is the whole visit; her own lines wait for the next
	end
PalletTown_PlayersHouse_1F_EventScript_MomLetterReplyNone::
	return

@  T-628, T-630: THE TELEPHONE, THE WIRE's far end (docs/wire-spike.md 3; the user, 2026-11-30: a telephone at home,
@  pick up to receive, call out to send). Picked up, it reads THE MAILBOX the companion wrote into the save (sector 30)
@  and plays every message the player has not heard, then writes the ack (sector 31). Calling out marks the outbox
@  and FLAG_WIRE_CALLING, which the companion's next SYNC answers. With THE WIRE OFF there is no tone. DRAFT.
PalletTown_PlayersHouse_1F_EventScript_Telephone::
	lock
	goto_if_unset FLAG_WIRE_ON, PalletTown_PlayersHouse_1F_EventScript_TelephoneDead
	special WireMailbox_Open
	goto_if_eq VAR_RESULT, 0, PalletTown_PlayersHouse_1F_EventScript_TelephoneQuiet
	goto_if_eq VAR_RESULT, 1, PalletTown_PlayersHouse_1F_EventScript_TelephoneNothingNew
	call_if_eq VAR_0x8004, 1, PalletTown_PlayersHouse_1F_EventScript_TelephoneOneMessage
	call_if_ne VAR_0x8004, 1, PalletTown_PlayersHouse_1F_EventScript_TelephoneMessages
	setvar VAR_0x8005, 0
PalletTown_PlayersHouse_1F_EventScript_TelephoneNext::
	special WireMailbox_Play
	goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_1F_EventScript_TelephoneHeard
	msgbox gStringVar4
	addvar VAR_0x8005, 1
	goto PalletTown_PlayersHouse_1F_EventScript_TelephoneNext

PalletTown_PlayersHouse_1F_EventScript_TelephoneOneMessage::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneOneMessage
	return

PalletTown_PlayersHouse_1F_EventScript_TelephoneMessages::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneMessages
	return

PalletTown_PlayersHouse_1F_EventScript_TelephoneHeard::
	special WireMailbox_Ack
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneHeard
	goto PalletTown_PlayersHouse_1F_EventScript_TelephoneCallOut

PalletTown_PlayersHouse_1F_EventScript_TelephoneQuiet::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneQuiet
	goto PalletTown_PlayersHouse_1F_EventScript_TelephoneCallOut

PalletTown_PlayersHouse_1F_EventScript_TelephoneNothingNew::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneNothingNew
PalletTown_PlayersHouse_1F_EventScript_TelephoneCallOut::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneAskCall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_1F_EventScript_TelephoneHangUp
	special WireMailbox_CallOut
	setflag FLAG_WIRE_CALLING
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneCalled
	call EventScript_AskSaveGame
	release
	end

PalletTown_PlayersHouse_1F_EventScript_TelephoneHangUp::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneHangUp
	release
	end

PalletTown_PlayersHouse_1F_EventScript_TelephoneDead::
	msgbox PalletTown_PlayersHouse_1F_Text_TelephoneDead
	release
	end
