@  The DEBUG submenu's two field entries. 9.3's scaffolding is a start-menu
@  submenu, and everything in it so far is one C call -- heal, restock, play a
@  track. These two are not: one warps and one wants a yes/no box, and both of
@  those are things the script engine already does properly.
@
@  Assembled only into the debug ROM. The Makefile passes DAEMONS_DEBUG to the
@  assembler as well as to the C preprocessor, so a script can be fenced the
@  same way a function is.
.if DAEMONS_DEBUG == 1

@  THE RECORD. Warps to the Hall of Fame and lets that map's own on-frame
@  script do all of it: CRYSTAL CLEAR congratulates you, FLDEFF_HALL_OF_FAME_
@  RECORD puts your name in, EventScript_SetDefeatedEliteFourFlagsVars sets
@  FLAG_SYS_GAME_CLEAR, the respawn moves to BLANCHE, and EnterHallOfFame runs
@  the credits and wakes you at home. Nothing here reimplements any of that.
@  T-394: GAME EVENTS. src/daemons_debug_events.c puts each page up and does the row chosen; this only loops, showing
@  what was done above the next list, until B closes it.
DaemonsDebug_EventScript_GameEvents::
	lockall
	special DaemonsDebug_EventsStart
DaemonsDebug_EventScript_GameEventsLoop::
	message gStringVar4
	waitmessage
	special DaemonsDebug_EventsChoose
	waitstate
	goto_if_eq VAR_RESULT, 0x7F, DaemonsDebug_EventScript_GameEventsEnd
	special DaemonsDebug_EventsAsk
	goto_if_eq VAR_0x8004, TRUE, DaemonsDebug_EventScript_GameEventsAsk
	goto_if_eq VAR_0x8004, 2, DaemonsDebug_EventScript_GameEventsArt
	goto_if_eq VAR_0x8004, 3, DaemonsDebug_EventScript_GameEventsEvolve
	goto_if_eq VAR_0x8004, 4, DaemonsDebug_EventScript_Profile
DaemonsDebug_EventScript_GameEventsDo::
	special DaemonsDebug_EventsDo
	goto DaemonsDebug_EventScript_GameEventsLoop

@  A row that cannot be taken back (EVERYTHING) asks first. The row waits in VAR_0x8005 while the YES/NO has
@  VAR_RESULT.
DaemonsDebug_EventScript_GameEventsAsk::
	copyvar VAR_0x8005, VAR_RESULT
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_GameEventsNotDone
	copyvar VAR_RESULT, VAR_0x8005
	goto DaemonsDebug_EventScript_GameEventsDo

DaemonsDebug_EventScript_GameEventsNotDone::
	special DaemonsDebug_EventsNotDone
	goto DaemonsDebug_EventScript_GameEventsLoop

@  T-452: ART C, the 28 daemons arm C redrew, old then new, on the battle's terrain (src/daemons_debug_artc.c). A native
@  call rather than a special: the specials table is in the release ROMs as well.
DaemonsDebug_EventScript_GameEventsArt::
	closemessage
	fadescreen FADE_TO_BLACK
	callnative DaemonsDebug_ArtCOpen
	waitstate
	goto DaemonsDebug_EventScript_GameEventsLoop

@  T-608: USE THE ITEM ON SLOT 1 with an evolution item. The scene leaves the field, and coming back to a list left
@  open under it hung the game on its first B (the heap's assert, in FreeInternal, as the list was freed), so GAME
@  EVENTS closes first and the scene ends on the field, as the bag's own path does (src/daemons_feelings.c).
DaemonsDebug_EventScript_GameEventsEvolve::
	closemessage
	releaseall
	special DaemonsDebug_EventsDo
	end

@  T-816: THE PROFILE, unbeaten, on CORPUS's tenth floor: the player arrives by the stairs, two steps from her. YES
@  fills the file with the type of slot 1's first routine; NO leaves it as the run has written it.
DaemonsDebug_EventScript_Profile::
	msgbox DaemonsDebug_Text_Profile, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_ProfileGo
	callnative Profile_DebugFavourLead
DaemonsDebug_EventScript_ProfileGo::
	cleartrainerflag TRAINER_CORPUS_PROFILE
	clearflag FLAG_HIDE_SILPH_ROCKETS
	closemessage
	warp MAP_SILPH_CO_10F, 8, 4
	waitstate
	releaseall
	end

DaemonsDebug_EventScript_GameEventsEnd::
	closemessage
	releaseall
	end

DaemonsDebug_EventScript_TheRecord::
	lockall
	msgbox DaemonsDebug_Text_TheRecord, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	closemessage
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME, 5, 12
	waitstate
	releaseall
	end

@  THE ISLANDS. The ferry at ARDOR PORT is the general route -- it needs the
@  S.S. ANNE gone (VERMILION scene 3) and CELIO's quest at 5, which is the
@  point the RAINBOW PASS is handed over. The two map flags are the region
@  map's, and the two passes are the items the sailor never actually checks.
@
@  Deliberately NOT set past 5: recovering the SAPPHIRE is real content, and a
@  debug jump that skips content is a debug jump that stops you testing it.
DaemonsDebug_EventScript_TheIslands::
	lockall
@  The warning is only true while the S.S. ANNE is still in. Once VERMILION is
@  at scene 3 she has already gone -- either she sailed on her own as you
@  stepped off her, or this button sailed her earlier -- and a warning that is
@  wrong half the time teaches the reader to skip the box.
	goto_if_ge VAR_MAP_SCENE_VERMILION_CITY, 3, DaemonsDebug_EventScript_IslandsAsk
	msgbox DaemonsDebug_Text_TheIslandsAnneIsIn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	goto DaemonsDebug_EventScript_IslandsOpen
	end

DaemonsDebug_EventScript_IslandsAsk::
	msgbox DaemonsDebug_Text_TheIslands, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	goto DaemonsDebug_EventScript_IslandsOpen
	end

DaemonsDebug_EventScript_IslandsOpen::
	setflag FLAG_SYS_SEVII_MAP_123
	setflag FLAG_SYS_SEVII_MAP_4567
	setflag FLAG_WORLD_MAP_ONE_ISLAND
	additem ITEM_TRI_PASS
	additem ITEM_RAINBOW_PASS
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5
	playfanfare MUS_OBTAIN_KEY_ITEM
	message DaemonsDebug_Text_IslandsOpened
	waitmessage
	waitfanfare
	closemessage
	releaseall
	end

@  ENCOUNTER. The daemon is already built -- DbgInvokeCallback calls
@  CreateScriptedWildMon before handing over -- because dowildbattle stops the
@  script context and gives the resume to the battle's saved callback, so it
@  needs a script to come back to. This is that script.
DaemonsDebug_EventScript_Invoke::
	lockall
	dowildbattle
	releaseall
	end

DaemonsDebug_EventScript_Cancel::
	closemessage
	releaseall
	end

@  THE DIPLOMA. What passing the paper gives -- the flag the Reading Room checks, the DIPLOMA itself, and the end
@  of exam season -- without the paper. It skips the Owl's signing on purpose and says so first, the way the
@  ISLANDS warning does: sit the paper before this if the paper is what you are testing.
DaemonsDebug_EventScript_TheDiploma::
	lockall
	goto_if_set FLAG_GOT_DIPLOMA, DaemonsDebug_EventScript_DiplomaAlready
	msgbox DaemonsDebug_Text_TheDiploma, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_GOT_DIPLOMA
	setvar VAR_SCHOOL_SEASON, 3
	giveitem_msg DaemonsDebug_Text_DiplomaGiven, ITEM_DIPLOMA
	closemessage
	releaseall
	end

DaemonsDebug_EventScript_DiplomaAlready::
	msgbox DaemonsDebug_Text_DiplomaAlready
	closemessage
	releaseall
	end

@  DOLDRUM CAVE (T-251). The guard stands aside at the REVIEW BOARD; this skips that, and asks which side of the
@  second gate to stand on -- without the understanding (grey, recomposed, the LATENT abstraction) or with it.
DaemonsDebug_EventScript_Doldrum::
	lockall
	msgbox DaemonsDebug_Text_DoldrumWithout, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_DoldrumUnread
	msgbox DaemonsDebug_Text_DoldrumWith, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_UNDERSTANDING_FIRST
	goto DaemonsDebug_EventScript_DoldrumGo
	end

DaemonsDebug_EventScript_DoldrumUnread::
	clearflag FLAG_UNDERSTANDING_FIRST
	goto DaemonsDebug_EventScript_DoldrumGo
	end

DaemonsDebug_EventScript_DoldrumGo::
	setflag FLAG_HIDE_CERULEAN_CAVE_GUARD
	closemessage
	warp MAP_CERULEAN_CITY, 1, 14
	waitstate
	releaseall
	end

@  ARTSAI (T-235). What solving the Five Witnesses gives -- the TRANSCRIPT in LAB NOTES -- and REVEAL, which reading
@  the drawing needs, then the station, standing at the table.
DaemonsDebug_EventScript_Artsai::
	lockall
	msgbox DaemonsDebug_Text_Artsai, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_ARTSAI_PAGE
	setflag FLAG_GOT_REVEAL
	closemessage
	warp MAP_ROUTE21_NORTH_STATION, 5, 5
	waitstate
	releaseall
	end

@  CRYSTAL (T-257). The ending's flag set -- she has read the payload and is home -- and the INDEX's page cleared,
@  so speaking to her plays the scene again; then her lab. Setting the payload also opens THE ANNEX and changes the
@  Quicksilver sign, as the ending does.
DaemonsDebug_EventScript_Crystal::
	lockall
	msgbox DaemonsDebug_Text_Crystal, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_CRYSTAL_READ_PAYLOAD
	clearflag FLAG_CRYSTAL_GONE
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	clearflag FLAG_INDEX_WRITES
	closemessage
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 5
	waitstate
	releaseall
	end

@  WARDEN (T-260). The TOKEN in the POOL, picked up as the SAFARI ZONE would have it, then his house.
DaemonsDebug_EventScript_Warden::
	lockall
	msgbox DaemonsDebug_Text_Warden, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	additem ITEM_GOLD_TEETH
	setflag FLAG_HIDE_SAFARI_ZONE_WEST_GOLD_TEETH
	clearflag FLAG_GOT_HM04
	closemessage
	warp MAP_FUCHSIA_CITY_WARDENS_HOUSE, 5, 7
	waitstate
	releaseall
	end

@ Goal B: the glitch, on whatever map you are on.
DaemonsDebug_EventScript_Glitch::
	lockall
	setvar VAR_0x8004, 0
	special DaemonsGlitch
	waitstate
	releaseall
	end

@  FIR (T-10). The S.S. ANNE sailed (so her voyage is over, as ISLANDS warns), the fir not yet heard in its key, the
@  band's sheet in the NOTEBOOK or not, and the pier's far strip beside the fir -- walked to along the boardwalk since
@  T-435, so this saves the walk, not SURF.
DaemonsDebug_EventScript_Fir::
	lockall
	msgbox DaemonsDebug_Text_Fir, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	clearflag FLAG_FIR_IN_KEY
	clearflag FLAG_NOTEBOOK_LOOSE_KEY
	msgbox DaemonsDebug_Text_FirSheet, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_FirSheet
	call_if_lt VAR_MAP_SCENE_VERMILION_CITY, 3, DaemonsDebug_EventScript_FirSail
	closemessage
	warp MAP_SSANNE_EXTERIOR, 57, 27
	waitstate
	releaseall
	end

@  FIR IN PORT (T-435, the user, 2026-10-21). The same, with the S.S. ANNE still in port (her scene back below 2, the
@  ship shown, the S.S. TICKET held so the pier's gate lets you by): the boardwalk is the way to the fir before she
@  sails, and the walk back to VERMILION is the test.
DaemonsDebug_EventScript_FirPort::
	lockall
	msgbox DaemonsDebug_Text_FirPort, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	clearflag FLAG_FIR_IN_KEY
	clearflag FLAG_NOTEBOOK_LOOSE_KEY
	msgbox DaemonsDebug_Text_FirSheet, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_FirSheet
	setvar VAR_MAP_SCENE_VERMILION_CITY, 0
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 0
	clearflag FLAG_HIDE_SS_ANNE
	setflag FLAG_GOT_SS_TICKET
	closemessage
	warp MAP_SSANNE_EXTERIOR, 57, 27
	waitstate
	releaseall
	end

DaemonsDebug_EventScript_FirSheet::
	setflag FLAG_NOTEBOOK_LOOSE_KEY
	return

DaemonsDebug_EventScript_FirSail::
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	setflag FLAG_GOT_HM01
	return

@  WITNESSES (T-235). Every understanding set and the TRANSCRIPT taken back, so the reward answers; then the MANSION,
@  in the room. Where to stand is still the witnesses' to tell.
DaemonsDebug_EventScript_Witness::
	lockall
	msgbox DaemonsDebug_Text_Witness, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_UNDERSTANDING_FIRST
	setflag FLAG_UNDERSTANDING_SCHOOL
	setflag FLAG_UNDERSTANDING_READING
	setflag FLAG_UNDERSTANDING_NOTES
	setflag FLAG_UNDERSTANDING_SCORN
	setflag FLAG_UNDERSTANDING_RETURN
	setflag FLAG_UNDERSTANDING_GUIDE
	clearflag FLAG_ARTSAI_PAGE
	closemessage
	warp MAP_POKEMON_MANSION_1F, 6, 8
	waitstate
	releaseall
	end

DaemonsDebug_Text_Fir::
	.string "DEBUG: the singing fir?\p"
	.string "The S.S. ANNE will have sailed,\n"
	.string "and you stand beside the fir.$"

DaemonsDebug_Text_FirPort::
	.string "DEBUG: the singing fir, with the\n"
	.string "S.S. ANNE still in port?\p"
	.string "You stand beside the fir; the\n"
	.string "boardwalk leads back to the pier.$"

DaemonsDebug_Text_FirSheet::
	.string "Hold the band's sheet?$"

@  NEXUS (T-395). The band's sheet held and the fir in its key, every grove found or none, and THE NEXUS, in front of
@  its Christmas tree.
DaemonsDebug_EventScript_Nexus::
	lockall
	msgbox DaemonsDebug_Text_Nexus, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_NOTEBOOK_LOOSE_KEY
	setflag FLAG_FIR_IN_KEY
	clearflag FLAG_HIDE_FIR_UNKEYED
	msgbox DaemonsDebug_Text_NexusGroves, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_NexusGroves
	call_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_NexusNoGroves
	closemessage
	warp MAP_NEXUS, 12, 5
	waitstate
	releaseall
	end

DaemonsDebug_EventScript_NexusGroves::
	setflag FLAG_VIRIDIAN_FOREST_GROVE_FOUND
	setflag FLAG_ROUTE25_GROVE_FOUND
	setflag FLAG_ROUTE1_GROVE_FOUND
	setflag FLAG_ROUTE24_GROVE_FOUND
	setflag FLAG_ROUTE8_GROVE_FOUND
	setflag FLAG_ROUTE11_GROVE_FOUND
	setflag FLAG_ROUTE13_GROVE_FOUND
	setflag FLAG_FIVE_ISLAND_MEADOW_GROVE_FOUND
	setflag FLAG_SIX_ISLAND_WATER_PATH_GROVE_FOUND
	setflag FLAG_THREE_ISLAND_BERRY_FOREST_GROVE_FOUND
	setflag FLAG_ONE_ISLAND_GROVE_FOUND
	setflag FLAG_TWO_ISLAND_GROVE_FOUND
	setflag FLAG_FOUR_ISLAND_GROVE_FOUND
	setflag FLAG_SEVEN_ISLAND_GROVE_FOUND
	return

DaemonsDebug_EventScript_NexusNoGroves::
	clearflag FLAG_VIRIDIAN_FOREST_GROVE_FOUND
	clearflag FLAG_ROUTE25_GROVE_FOUND
	clearflag FLAG_ROUTE1_GROVE_FOUND
	clearflag FLAG_ROUTE24_GROVE_FOUND
	clearflag FLAG_ROUTE8_GROVE_FOUND
	clearflag FLAG_ROUTE11_GROVE_FOUND
	clearflag FLAG_ROUTE13_GROVE_FOUND
	clearflag FLAG_FIVE_ISLAND_MEADOW_GROVE_FOUND
	clearflag FLAG_SIX_ISLAND_WATER_PATH_GROVE_FOUND
	clearflag FLAG_THREE_ISLAND_BERRY_FOREST_GROVE_FOUND
	clearflag FLAG_ONE_ISLAND_GROVE_FOUND
	clearflag FLAG_TWO_ISLAND_GROVE_FOUND
	clearflag FLAG_FOUR_ISLAND_GROVE_FOUND
	clearflag FLAG_SEVEN_ISLAND_GROVE_FOUND
	return

@  BREATHVERSE (T-417, the user 2026-10-18). The islet through ROUTE 2's palm, arriving beside its palm as the palm takes
@  you; YES to the second question puts CONTEXT's FLUTE back in the sand (CONTENT's islet has none either way).
DaemonsDebug_EventScript_Breathverse::
	lockall
	msgbox DaemonsDebug_Text_Breath, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	msgbox DaemonsDebug_Text_BreathFlute, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_BreathFlute
	closemessage
	warp MAP_BREATHVERSE, 13, 12
	waitstate
	releaseall
	end

DaemonsDebug_EventScript_BreathFlute::
	clearflag FLAG_GOT_INSTRUMENT
	removeitem ITEM_FLUTE
	return

@ T-585: ROUTE 24's grove with the fir in its key -- THE GARDEN OF ECHOES. YES to the hare's visit again (its flag and
@ the visits cleared: a few pages); NO keeps both as they are. In by ROUTE 24's tree, where the player arrives.
DaemonsDebug_EventScript_Garden::
	lockall
	msgbox DaemonsDebug_Text_Garden, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DaemonsDebug_EventScript_Cancel
	setflag FLAG_NOTEBOOK_LOOSE_KEY
	setflag FLAG_FIR_IN_KEY
	clearflag FLAG_HIDE_FIR_UNKEYED
	msgbox DaemonsDebug_Text_GardenHare, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, DaemonsDebug_EventScript_GardenAgain
	closemessage
	warp MAP_ROUTE24_GROVE, 8, 8
	waitstate
	releaseall
	end

DaemonsDebug_EventScript_GardenAgain::
	clearflag FLAG_GARDEN_HARE_GONE
	setvar VAR_GARDEN_VISITS, 0
	return

DaemonsDebug_Text_Profile::
	.string "DEBUG: a file full of slot 1's\n"
	.string "first routine's type?$"

DaemonsDebug_Text_Garden::
	.string "DEBUG: THE GARDEN OF ECHOES?\p"
	.string "ROUTE 24's grove, the fir in\n"
	.string "its key.$"

DaemonsDebug_Text_GardenHare::
	.string "The hare's visit again?$"

DaemonsDebug_Text_Breath::
	.string "DEBUG: BREATHVERSE?$"

DaemonsDebug_Text_BreathFlute::
	.string "Put the FLUTE back in the sand?$"

DaemonsDebug_Text_Nexus::
	.string "DEBUG: THE NEXUS?\p"
	.string "The band's sheet held, and the\n"
	.string "fir in its key.$"

DaemonsDebug_Text_NexusGroves::
	.string "Every grove found?$"

DaemonsDebug_Text_Witness::
	.string "DEBUG: the WITNESSES' reward?\p"
	.string "Every understanding is set, and the\n"
	.string "TRANSCRIPT is taken back.$"

DaemonsDebug_Text_Crystal::
	.string "DEBUG: CRYSTAL home after the\n"
	.string "payload?\p"
	.string "The ending's flag is set. Speak to\n"
	.string "her in her lab.$"

DaemonsDebug_Text_Warden::
	.string "DEBUG: the GATEKEEPER's TOKEN?\p"
	.string "It goes in the POOL. Speak to him\n"
	.string "to hand it back.$"

DaemonsDebug_Text_TheRecord::
	.string "DEBUG: enter the RECORD?\p"
	.string "You will be taken to the HALL, your\n"
	.string "party will be entered, and the\l"
	.string "credits will run.$"

DaemonsDebug_Text_TheIslands::
	.string "DEBUG: open THE MARGINS?\p"
	.string "The ferry at ARDOR PORT will sail,\n"
	.string "and both passes go in the POOL.$"

DaemonsDebug_Text_TheIslandsAnneIsIn::
	.string "DEBUG: open THE MARGINS?\p"
	.string "The ferry at ARDOR PORT will sail,\n"
	.string "and both passes go in the POOL.\p"
	.string "The S.S. ANNE uses the same berth\n"
	.string "and the same sailor, so she will\l"
	.string "have gone. Board her first if you\l"
	.string "want her.$"

DaemonsDebug_Text_TheDiploma::
	.string "DEBUG: take the DIPLOMA?\p"
	.string "THE READING ROOM will let you in.\n"
	.string "The Owl's signing is skipped, so sit\l"
	.string "the paper first if you are testing it.$"

DaemonsDebug_Text_DiplomaGiven::
	.string "DEBUG: the DIPLOMA is in the POOL.$"

DaemonsDebug_Text_DiplomaAlready::
	.string "DEBUG: you already hold\n"
	.string "the DIPLOMA.$"

DaemonsDebug_Text_DoldrumWithout::
	.string "DEBUG: DOLDRUM CAVE.\p"
	.string "Go in WITHOUT the understanding?$"

DaemonsDebug_Text_DoldrumWith::
	.string "Go in WITH it, then?$"

DaemonsDebug_Text_Artsai::
	.string "DEBUG: take the TRANSCRIPT?\p"
	.string "LAB NOTES gets it, REVEAL is\n"
	.string "installed, and you go to the station.$"

DaemonsDebug_Text_IslandsOpened::
	.string "The ferry at ARDOR PORT is running.$"

.endif
