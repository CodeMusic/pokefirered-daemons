#ifndef GUARD_CONSTANTS_VARS_H
#define GUARD_CONSTANTS_VARS_H

#define VARS_START 0x4000

// Temporary variables. Temp vars are cleared every time a map is loaded.
#define TEMP_VARS_START            0x4000
#define VAR_TEMP_0                 (TEMP_VARS_START + 0x0)
#define VAR_TEMP_1                 (TEMP_VARS_START + 0x1)
#define VAR_TEMP_2                 (TEMP_VARS_START + 0x2)
#define VAR_TEMP_3                 (TEMP_VARS_START + 0x3)
#define VAR_TEMP_4                 (TEMP_VARS_START + 0x4)
#define VAR_TEMP_5                 (TEMP_VARS_START + 0x5)
#define VAR_TEMP_6                 (TEMP_VARS_START + 0x6)
#define VAR_TEMP_7                 (TEMP_VARS_START + 0x7)
#define VAR_TEMP_8                 (TEMP_VARS_START + 0x8)
#define VAR_TEMP_9                 (TEMP_VARS_START + 0x9)
#define VAR_TEMP_A                 (TEMP_VARS_START + 0xA)
#define VAR_TEMP_B                 (TEMP_VARS_START + 0xB)
#define VAR_TEMP_C                 (TEMP_VARS_START + 0xC)
#define VAR_TEMP_D                 (TEMP_VARS_START + 0xD)
#define VAR_TEMP_E                 (TEMP_VARS_START + 0xE)
#define VAR_TEMP_F                 (TEMP_VARS_START + 0xF)
#define TEMP_VARS_END              VAR_TEMP_F

// Object event graphics IDs which can be changed by
// script commands.
#define VAR_OBJ_GFX_ID_0                    0x4010
#define VAR_OBJ_GFX_ID_1                    0x4011
#define VAR_OBJ_GFX_ID_2                    0x4012
#define VAR_OBJ_GFX_ID_3                    0x4013
#define VAR_OBJ_GFX_ID_4                    0x4014
#define VAR_OBJ_GFX_ID_5                    0x4015
#define VAR_OBJ_GFX_ID_6                    0x4016
#define VAR_OBJ_GFX_ID_7                    0x4017
#define VAR_OBJ_GFX_ID_8                    0x4018
#define VAR_OBJ_GFX_ID_9                    0x4019
#define VAR_OBJ_GFX_ID_A                    0x401A
#define VAR_OBJ_GFX_ID_B                    0x401B
#define VAR_OBJ_GFX_ID_C                    0x401C
#define VAR_OBJ_GFX_ID_D                    0x401D
#define VAR_OBJ_GFX_ID_E                    0x401E
#define VAR_OBJ_GFX_ID_F                    0x401F

// If nonzero, counts down by one every step.
// When it hits zero, repel's effect wears off.
#define VAR_REPEL_STEP_COUNT                0x4020

// Counts up every step. Wraps around at 128.
// When wraparound occurs, the friendship of
// every party poke gets a slight boost.
#define VAR_HAPPINESS_STEP_COUNTER          0x4021

// Counts up every step while a party Pokemon is
// poisoned. Wraps around at 5. When wraparound
// occurs, every party Pokemon with the PSN status
// takes 1 point of damage.
// This is a deviation from the typical rate in
// the series, which is 1 damage every 4 steps.
#define VAR_POISON_STEP_COUNTER             0x4022

// Step counter. Caps at 1500. If you enter a map with
// renewable hidden items and this counter is capped,
// the counter resets to 0 and all renewable hidden
// item flags are resampled.
#define VAR_RENEWABLE_ITEM_STEP_COUNTER     0x4023

// Determines which wild encounter set to use in the
// Altering Cave. Incremented by Mystery Event.
// Wraps around at 10.
#define VAR_ALTERING_CAVE_WILD_SET          0x4024

// Step counter set to 500 at game start. When you get
// a massage from Daisy, it resets to 0. Caps at 500.
#define VAR_MASSAGE_COOLDOWN_STEP_COUNTER   0x4025

// Step counter. Wraps around at 100. Used to
// determine whether the player has reached the
// triangle in time.
#define VAR_DEOXYS_INTERACTION_STEP_COUNTER 0x4026

// Bits 0-11 are the number of mons in all boxes
// with the species sanity bit set.
// Bits 12-15 are the same for the player's party.
// Used by Quest Log.
#define VAR_QUEST_LOG_MON_COUNTS           0x4027
#define VAR_WONDER_NEWS_STEP_COUNTER       0x4028
#define VAR_0x4029                         0x4029
#define VAR_0x402A                         0x402A
#define VAR_0x402B                         0x402B
#define VAR_0x402C                         0x402C
#define VAR_0x402D                         0x402D
#define VAR_0x402E                         0x402E

#define VAR_0x402F                         0x402F

#define VAR_ICE_STEP_COUNT                 0x4030
#define VAR_STARTER_MON                    0x4031 // 0: Bulbasaur, 1: Squirtle, 2: Charmander
#define VAR_RESET_RTC_ENABLE               0x4032
#define VAR_ENIGMA_BERRY_AVAILABLE         0x4033

#define VAR_0x4034                         0x4034
#define VAR_RESORT_GOREGEOUS_STEP_COUNTER  0x4035
#define VAR_RESORT_GORGEOUS_REQUESTED_MON  0x4036
#define VAR_PC_BOX_TO_SEND_MON             0x4037
#define VAR_FANCLUB_FAN_COUNTER            0x4038
#define VAR_FANCLUB_LOSE_FAN_TIMER         0x4039
#define VAR_ELEVATOR_FLOOR                 0x403A
#define VAR_RESORT_GORGEOUS_REWARD         0x403B
#define VAR_0x403C                         0x403C // Set to 0x0302, never read
#define VAR_HERACROSS_SIZE_RECORD          0x403D
#define VAR_DEOXYS_INTERACTION_NUM         0x403E
#define VAR_0x403F                         0x403F
#define VAR_MAGIKARP_SIZE_RECORD           0x4040
#define VAR_0x4041                         0x4041
#define VAR_TRAINER_CARD_MON_ICON_TINT_IDX 0x4042
#define VAR_TRAINER_CARD_MON_ICON_1        0x4043
#define VAR_TRAINER_CARD_MON_ICON_2        0x4044
#define VAR_TRAINER_CARD_MON_ICON_3        0x4045
#define VAR_TRAINER_CARD_MON_ICON_4        0x4046
#define VAR_TRAINER_CARD_MON_ICON_5        0x4047
#define VAR_TRAINER_CARD_MON_ICON_6        0x4048
#define VAR_HOF_BRAG_STATE                 0x4049
#define VAR_EGG_BRAG_STATE                 0x404A
#define VAR_LINK_WIN_BRAG_STATE            0x404B
#define VAR_POKELOT_RND2                   0x404C
#define VAR_QL_ENTRANCE                    0x404D
#define VAR_NATIONAL_DEX                   0x404E
#define VAR_LOTAD_SIZE_RECORD              0x404F

// Map Scene
#define VAR_MAP_SCENE_PALLET_TOWN_OAK                                          0x4050
#define VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN                                    0x4051
#define VAR_MAP_SCENE_CERULEAN_CITY_RIVAL                                      0x4052
#define VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER                                0x4053
#define VAR_MAP_SCENE_ROUTE22                                                  0x4054
#define VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB                           0x4055
#define VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F                             0x4056
#define VAR_MAP_SCENE_VIRIDIAN_CITY_MART                                       0x4057
#define VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE                                 0x4058
#define VAR_MAP_SCENE_POKEMON_TOWER_6F                                         0x4059
#define VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR                                   0x405A
#define VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR                                     0x405B
#define VAR_MAP_SCENE_SILPH_CO_7F                                              0x405C
#define VAR_MAP_SCENE_POKEMON_TOWER_2F                                         0x405D
#define VAR_MAP_SCENE_ROUTE16                                                  0x405E
#define VAR_MAP_SCENE_ROUTE23                                                  0x405F
#define VAR_MAP_SCENE_SILPH_CO_11F                                             0x4060
#define VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F                                    0x4061
#define VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES                        0x4062
#define VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F                                      0x4063
#define VAR_MAP_SCENE_VICTORY_ROAD_1F                                          0x4064
#define VAR_MAP_SCENE_VICTORY_ROAD_2F_BOULDER1                                 0x4065
#define VAR_MAP_SCENE_VICTORY_ROAD_2F_BOULDER2                                 0x4066
#define VAR_MAP_SCENE_VICTORY_ROAD_3F                                          0x4067
#define VAR_MAP_SCENE_POKEMON_LEAGUE                                           0x4068
#define VAR_MAP_SCENE_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM_WHICH_FOSSIL 0x4069
#define VAR_MAP_SCENE_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM_REVIVE_STATE 0x406A
#define VAR_MAP_SCENE_ROUTE24                                                  0x406B
#define VAR_MAP_SCENE_PEWTER_CITY                                              0x406C
#define VAR_0x406D                                                             0x406D
#define VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE                        0x406E
#define VAR_CABLE_CLUB_STATE                                                   0x406F
#define VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY                                    0x4070
#define VAR_MAP_SCENE_CINNABAR_ISLAND                                          0x4071
#define VAR_0x4072                                                             0x4072
#define VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB                    0x4073
#define VAR_MAP_SCENE_SEVEN_ISLAND_HOUSE_ROOM1                                 0x4074
#define VAR_MAP_SCENE_ONE_ISLAND_HARBOR                                        0x4075
#define VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F                             0x4076
#define VAR_0x4077                                                             0x4077
#define VAR_MAP_SCENE_TWO_ISLAND                                               0x4078
#define VAR_MAP_SCENE_TWO_ISLAND_JOYFUL_GAME_CORNER                            0x4079
#define VAR_0x407A                                                             0x407A
#define VAR_MAP_SCENE_THREE_ISLAND                                             0x407B
#define VAR_MAP_SCENE_POKEMON_CENTER_TEALA                                     0x407C
#define VAR_MAP_SCENE_CERULEAN_CITY_ROCKET                                     0x407D
#define VAR_MAP_SCENE_VERMILION_CITY                                           0x407E
#define VAR_MAP_SCENE_MT_EMBER_EXTERIOR                                        0x407F
#define VAR_MAP_SCENE_ICEFALL_CAVE_BACK                                        0x4080
#define VAR_MAP_SCENE_SAFFRON_CITY_DOJO                                        0x4081
#define VAR_MAP_SCENE_TRAINER_TOWER                                            0x4082
#define VAR_MAP_SCENE_FIVE_ISLAND_LOST_CAVE_ROOM10                             0x4083
#define VAR_MAP_SCENE_FIVE_ISLAND_RESORT_GORGEOUS                              0x4084
#define VAR_MAP_SCENE_INDIGO_PLATEAU_EXTERIOR                                  0x4085
#define VAR_MAP_SCENE_FOUR_ISLAND                                              0x4086
#define VAR_0x4087                                                             0x4087
#define VAR_MAP_SCENE_ROCKET_WAREHOUSE                                         0x4088
#define VAR_MAP_SCENE_SIX_ISLAND_POKEMON_CENTER_1F                             0x4089
#define VAR_MAP_SCENE_CINNABAR_ISLAND_2                                        0x408A
#define VAR_MAP_SCENE_MT_MOON_B2F                                              0x408B


// T-217: 0x408C-0x40A9 are CALLOW SCHOOL's. Thirty were defined and referenced by nothing (2026-09-22).
// The exam stores ANSWERS, not a score -- three bits each (0 unanswered, 1-4 A-D), five to a var, from
// VAR_SCHOOL_EXAM_ANSWERS on: 23 vars hold 115, and the whole school is designed for 112.
#define VAR_SCHOOL_EXAM_BEST       0x408C
#define VAR_SCHOOL_EXAM_LAST       0x408D
#define VAR_SCHOOL_EXAM_ATTEMPTS   0x408E
#define VAR_SCHOOL_EXAM_ANSWERS    0x408F
#define VAR_SCHOOL_RESERVED_4090   0x4090
#define VAR_SCHOOL_RESERVED_4091   0x4091
#define VAR_SCHOOL_RESERVED_4092   0x4092
#define VAR_SCHOOL_RESERVED_4093   0x4093
#define VAR_SCHOOL_RESERVED_4094   0x4094
#define VAR_SCHOOL_RESERVED_4095   0x4095
#define VAR_SCHOOL_RESERVED_4096   0x4096
#define VAR_SCHOOL_RESERVED_4097   0x4097
#define VAR_SCHOOL_RESERVED_4098   0x4098
#define VAR_SCHOOL_RESERVED_4099   0x4099
#define VAR_SCHOOL_RESERVED_409A   0x409A
#define VAR_SCHOOL_RESERVED_409B   0x409B
#define VAR_SCHOOL_RESERVED_409C   0x409C
#define VAR_SCHOOL_RESERVED_409D   0x409D
#define VAR_SCHOOL_RESERVED_409E   0x409E
#define VAR_SCHOOL_RESERVED_409F   0x409F
#define VAR_SCHOOL_RESERVED_40A0   0x40A0
#define VAR_SCHOOL_RESERVED_40A1   0x40A1
#define VAR_SCHOOL_RESERVED_40A2   0x40A2
#define VAR_SCHOOL_RESERVED_40A3   0x40A3
#define VAR_SCHOOL_RESERVED_40A4   0x40A4
#define VAR_SCHOOL_RESERVED_40A5   0x40A5
#define VAR_SCHOOL_SEASON          0x40A6 // T-219: 0 before the TEXTBOOK, 1 holding it (armed), 2 exam season
#define VAR_READING_ROOM           0x40A7 // T-218: 1 once the attendant has seen the DIPLOMA
#define VAR_SCHOOL_RESERVED_40A8   0x40A8
#define VAR_SCHOOL_RESERVED_40A9   0x40A9

#define VAR_QLBAK_TRAINER_REMATCHES 0x40AA // array of 4
#define VAR_QLBAK_MAP_LAYOUT        0x40AE

#define VAR_TERMINAL_LAST_HELP     0x40AF // T-264: the last HELP answer, +1 (0 none yet)
#define VAR_TERMINAL_LAST_TUNE     0x40B0 // T-264: the last TUNE, +1
#define VAR_DREAM_PROGRESS         0x40B1 // T-347: main-path steps done + 1, and bit 15 once the first dream is told
#define VAR_DREAM_HEALS            0x40B2 // T-347: heals since progress last moved (or since she last offered)
#define VAR_0x40B3                 0x40B3
#define VAR_PORTHOLE               0x40B4
#define VAR_EVENT_PICHU_SLOT       0x40B5
#define VAR_MYSTERY_GIFT_1         0x40B6
#define VAR_MYSTERY_GIFT_2         0x40B7
#define VAR_MYSTERY_GIFT_3         0x40B8
#define VAR_MYSTERY_GIFT_4         0x40B9
#define VAR_MYSTERY_GIFT_5         0x40BA
#define VAR_MYSTERY_GIFT_6         0x40BB
#define VAR_MYSTERY_GIFT_7         0x40BC
#define VAR_PLAY_FLED              0x40BD // T-417 P4: the hide flag of the last daemon that flew away, for MEND's song to call back
#define VAR_PLAY_DAY               0x40BE // T-417 P4: the day REFLECT's song last raised a REFLECTION, + 1
#define VAR_PLAY_KEY               0x40BF // T-417: the key the instrument last played in (0-11, C up); its wheel opens there
#define VAR_HOLIDAY_YEAR           0x40C0 // T-416: the year the holiday gifts were last given in (real year - 2000; play-time years have bit 15)
#define VAR_DREAM_LOG_STAMP        0x40C1 // T-412: when a dream began to wait -- 2 x its day + 1 if past dawn, + 1 (0 none waiting)
#define VAR_DREAM_LED              0x40C2 // T-412: the step + 1 of the attendant's last FIRST dream told, until where it led is said (0 none)
#define VAR_FEELINGS_PLAYED        0x40C3 // T-433: when the instrument last gladdened the lead (feelings ticks + 1; 0 never)
#define VAR_ERMINE_SEASON          0x40C4 // T-439: the season + 1 the ERMINE at RESORT SUBLIME last paid in (0 never)
#define VAR_OTHER_CAVE_LIGHT       0x40C5 // T-438: OTHER CAVE's visits, 1..4 round again -- its light (n - 1) and its wild set (0 never entered)
#define VAR_LEANS_TOLD             0x40C6 // T-459 C: leans in battle whose turn came (the NOTEBOOK's count)
#define VAR_LEANS_LANDED           0x40C7 // T-459 C: ... and of those, the ones that landed
#define VAR_READS_GIVEN            0x40C8 // T-459 B: reads given on arrival (the NOTEBOOK's count)
#define VAR_READS_LANDED           0x40C9 // T-459 B: ... and of those, the ones whose thing was found
#define VAR_READ_LOG_WHERE         0x40CA // T-459 B: THE LOG's newest read -- its mapsec, phrase, LANDED (daemons_reads.c)
#define VAR_READ_LOG_WHERE_1       0x40CB // T-459 B: VAR_READ_LOG_WHERE + 1, the next newest
#define VAR_READ_LOG_WHERE_2       0x40CC // T-459 B: + 2
#define VAR_READ_LOG_WHERE_3       0x40CD // T-459 B: + 3, the oldest kept (READ_LOG 4)
#define VAR_0x40CE                 0x40CE
#define VAR_FRONTIER_FACILITY      0x40CF
#define VAR_READ_LOG_THING         0x40D0 // T-459 B: the flag that says the newest read's thing was found, 0 none
#define VAR_READ_LOG_THING_1       0x40D1 // T-459 B: VAR_READ_LOG_THING + 1
#define VAR_READ_LOG_THING_2       0x40D2 // T-459 B: + 2
#define VAR_READ_LOG_THING_3       0x40D3 // T-459 B: + 3
//  T-462 (C-200, agreed with the companion 2026-10-28): ITS DREAMS. 0x40D4-0x40D7 are the COMPANION's -- written at a
//  SYNC that brings a new dream (the game closed), left as they are when there is none; the game only reads them.
#define VAR_ITS_DREAM              0x40D4 // low byte: the night's quality (0 none, 1 broken, 2 quiet, 3 vivid; bit 2 tucked
                                          //   in; T-831, bits 3-4 its tone: 0 none or STILL, 1 BRIGHT, 2 UNEASY,
                                          //   read by no one here yet); high byte: the dream's image, 0-15
                                          //   (DAEMONS docs/its_dreams.json)
#define VAR_ITS_DREAM_HOURS        0x40D5 // the night's length, in tenths of an hour
#define VAR_ITS_DREAM_NIGHTS       0x40D6 // low byte: nights since the last SYNC; high byte: rested nights (each capped 255)
#define VAR_ITS_DREAM_DAY          0x40D7 // the day the dream was had, counted from 2026-01-01 -- a new value is a new dream
//  ... and these are the GAME's (notebook.c), so a dream is filed once:
#define VAR_ITS_DREAM_FILED        0x40D8 // VAR_ITS_DREAM_DAY + 1 of the last dream filed (0 none yet)
#define VAR_ITS_DREAM_STAMP        0x40D9 // when the dream waiting began to wait, as VAR_DREAM_LOG_STAMP (0 none waiting)
#define VAR_ITS_DREAM_KINDS        0x40DA // the quality last filed for images 0-7, two bits each (image 0 lowest; 0 never)
#define VAR_ITS_DREAM_KINDS_2      0x40DB // ... and for images 8-15
#define VAR_OSRIC_RIDDLE           0x40DC // T-485: OSRIC HATTER's next riddle, A1-A4 as 0-3 (moved on as a visit's talk is told)
#define VAR_OSRIC_BOOK_RIDDLE      0x40DD // T-485: ... and his next book riddle, B1-B3 as 0-2, with THE HERMETIC LAYER held
#define VAR_HALLOWEEN_TREATS       0x40DE // T-483 (7): low 12 bits the day number (mod 4096), high 4 the treats given that day (13 at most)
#define VAR_SPELLS_KNOWN           0x40DF // T-483 (5): the SPELLBOOK's spells come off the page, bit SPELL_* (daemons_spellbook.h)
#define VAR_SPELLS_CAST            0x40E0 // T-483 (5): ... and each said at least once, bit SPELL_* (for the thirteenth;
                                          //   its own bit 13 is THE WITCHING HOUR said: once a playthrough)
#define VAR_SPELL_STATE            0x40E1 // T-483 (5): bits 0-1 the battle spell set on the next single battle (0 none,
                                          //   1 LENS, 2 FIELD, 3 PATTERN); 2-3 THE CONTRAST's turns of the light (0 none);
                                          //   4-15 the day it was said (the day number mod 4096)
#define VAR_SPELL_LEDGER           0x40E2 // T-483 (5): the ledger, never shown -- low byte REASON, high INTUITION
#define VAR_SPELL_LEDGER_2         0x40E3 // T-483 (5): ... low byte CONTENT, high CONTEXT (all four halved at 255)
#define VAR_SPELL_STATE_2          0x40E4 // T-483 (5): bits 0-1 THE PULL's calm on the next single battle (turns, 0 none);
                                          //   2-4 THE GREAT HAND's battles left; 5-9 the road it named (a dream step);
                                          //   10-11 the hand said last (1 SMALL, 2 GREAT, 0 none), for the 7+8 line;
                                          //   12-15 bits 0-3 of the first type THE MIRROR last saw through, + 1 (0 none;
                                          //   bit 4 is FLAG_SPELL_MIRRORED_HIGH), for THE PROCESS and THE SEAM's door
#define VAR_SPELL_STATE_3          0x40E5 // T-483 (5): bits 0-6 THE AWAKENINGs said (to 100, THE RETURN's door); 7 THE
                                          //   RETURN said since the last rest; 8 THE SMALL HAND held; 9-15 the clock
                                          //   hour the last hand was said in ((day * 24 + hour) mod 128)
#define VAR_DAILY_SLOTS            0x40E6
#define VAR_DAILY_WILDS            0x40E7
#define VAR_DAILY_BLENDER          0x40E8
#define VAR_DAILY_PLANTED_BERRIES  0x40E9
#define VAR_DAILY_PICKED_BERRIES   0x40EA
#define VAR_DAILY_ROULETTE         0x40EB
#define VAR_GARDEN_VISITS          0x40EC // T-585: arrivals at ROUTE 24's grove with its fir in key (capped at 255): the mole's sheaf and lines
#define VAR_0x40ED                 0x40ED
#define VAR_0x40EE                 0x40EE
#define VAR_0x40EF                 0x40EF
#define VAR_0x40F0                 0x40F0
#define VAR_DAILY_BP               0x40F1
#define VAR_0x40F2                 0x40F2
#define VAR_0x40F3                 0x40F3
#define VAR_0x40F4                 0x40F4
#define VAR_0x40F5                 0x40F5
#define VAR_0x40F6                 0x40F6
#define VAR_0x40F7                 0x40F7
#define VAR_0x40F8                 0x40F8
#define VAR_0x40F9                 0x40F9
#define VAR_0x40FA                 0x40FA
#define VAR_0x40FB                 0x40FB
#define VAR_0x40FC                 0x40FC
#define VAR_0x40FD                 0x40FD
#define VAR_0x40FE                 0x40FE
#define VAR_0x40FF                 0x40FF

#define VARS_END                   0x40FF
#define VARS_COUNT                 (VARS_END - VARS_START + 1)

#define SPECIAL_VARS_START         0x8000

#define VAR_0x8000                 0x8000
#define VAR_0x8001                 0x8001
#define VAR_0x8002                 0x8002
#define VAR_0x8003                 0x8003
#define VAR_0x8004                 0x8004
#define VAR_0x8005                 0x8005
#define VAR_0x8006                 0x8006
#define VAR_0x8007                 0x8007
#define VAR_0x8008                 0x8008
#define VAR_0x8009                 0x8009
#define VAR_0x800A                 0x800A
#define VAR_0x800B                 0x800B
#define VAR_FACING                 0x800C
#define VAR_RESULT                 0x800D
#define VAR_ITEM_ID                0x800E
#define VAR_LAST_TALKED            0x800F
#define VAR_MON_BOX_ID             0x8010
#define VAR_MON_BOX_POS            0x8011
#define VAR_TEXT_COLOR             0x8012
#define VAR_PREV_TEXT_COLOR        0x8013
#define VAR_0x8014                 0x8014 // Unknown/unused

#define SPECIAL_VARS_END           0x8014

// Text color ids for VAR_TEXT_COLOR / VAR_PREV_TEXT_COLOR
#define NPC_TEXT_COLOR_MALE      0 // Blue, for male NPCs
#define NPC_TEXT_COLOR_FEMALE    1 // Red, for female NPCs
#define NPC_TEXT_COLOR_MON       2 // Black, for Pokémon
#define NPC_TEXT_COLOR_NEUTRAL   3 // Black, for inanimate objects and messages from the game
#define NPC_TEXT_COLOR_DEFAULT 255 // If an NPC is selected, use the color specified by GetColorFromTextColorTable, otherwise use Neutral.

#endif // GUARD_CONSTANTS_VARS_H
