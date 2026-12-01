@ T-657, DRAFT: a line carved low on each island grove's fir, in the mirror alphabet (bible 9.40).
@ tools/gbagrove.py writes this file (DAEMONS); EventScript_SingingFir calls EventScript_FirCarving first.
EventScript_FirCarving::
	special Compass_CurrentMap
	goto_if_eq VAR_RESULT, MAP_ONE_ISLAND_GROVE, OneIsland_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_TWO_ISLAND_GROVE, TwoIsland_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_THREE_ISLAND_BERRY_FOREST_GROVE, ThreeIsland_BerryForest_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_FOUR_ISLAND_GROVE, FourIsland_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_FIVE_ISLAND_MEADOW_GROVE, FiveIsland_Meadow_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_SIX_ISLAND_WATER_PATH_GROVE, SixIsland_WaterPath_Grove_EventScript_Carving
	goto_if_eq VAR_RESULT, MAP_SEVEN_ISLAND_GROVE, SevenIsland_Grove_EventScript_Carving
	return

OneIsland_Grove_EventScript_Carving::
	msgbox OneIsland_Grove_Text_Carving
	return

TwoIsland_Grove_EventScript_Carving::
	msgbox TwoIsland_Grove_Text_Carving
	return

ThreeIsland_BerryForest_Grove_EventScript_Carving::
	msgbox ThreeIsland_BerryForest_Grove_Text_Carving
	return

FourIsland_Grove_EventScript_Carving::
	msgbox FourIsland_Grove_Text_Carving
	return

FiveIsland_Meadow_Grove_EventScript_Carving::
	msgbox FiveIsland_Meadow_Grove_Text_Carving
	return

SixIsland_WaterPath_Grove_EventScript_Carving::
	msgbox SixIsland_WaterPath_Grove_Text_Carving
	return

SevenIsland_Grove_EventScript_Carving::
	msgbox SevenIsland_Grove_Text_Carving
	return

OneIsland_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "LMV HVVW, GDL DZBH.$"

TwoIsland_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "HZNV GIVV, VEVIB DVZGSVI.$"

ThreeIsland_BerryForest_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "RG ZGV GSV YLLP DSLOV.$"

FourIsland_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "LMV HNZOO NZIP, ZMW RG HZD Z URI.$"

FiveIsland_Meadow_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "ULFI ELRXVH, LMV ZMHDVI.$"

SixIsland_WaterPath_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "VEVIB HGVK Z ORGGOV WLDMSROO.$"

SevenIsland_Grove_Text_Carving::
	.string "Something is carved low on the trunk.\p"
	.string "HSZKVW UILN XOZB MLYLWB HVVH.$"
