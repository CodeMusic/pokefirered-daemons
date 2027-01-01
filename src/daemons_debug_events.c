#include "global.h"
#include "daemons_spellbook.h"   // T-483 (5)
#include "daemons_unity.h"      // T-519 item 3: MENDED
#include "daemons_aurora.h"     // T-528: the groves lit, and the light's nights
#include "gflib.h"
#include "event_data.h"
#include "fame_checker.h"
#include "item.h"
#include "item_menu.h"         // T-608: gSpecialVar_ItemId
#include "list_menu.h"
#include "menu.h"
#include "menu_indicators.h"
#include "new_game.h"
#include "new_menu_helpers.h"
#include "notebook.h"
#include "play.h"
#include "script.h"
#include "string_util.h"
#include "task.h"
#include "teachy_tv.h"
#include "text_window.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/songs.h"
#include "daemons_holidays.h"        // T-416
#include "daemons_follower.h"        // T-18
#include "daemons_feelings.h"        // T-431
#include "daemons_mind.h"            // T-849
#include "daemons_three.h"           // T-454
#include "pokemon.h"
#include "pokemon_storage_system.h"   // T-473
#include "daemons_carried.h"         // T-473
#include "daemons_spirits.h"         // T-519
#include "constants/species.h"
#include "data/holiday_lines.h"      // T-416: THE YEAR's titles

//  T-394 (the user, 2026-10-08): "Debug mode starts with lots of things so you can't test some things." A new debug
//  game starts as a normal one does, and DEBUG -> GAME EVENTS hands the kit out one piece at a time, in the order the
//  story gives each piece. A row marked + is held, a row marked · is not; A on it gives or takes it away (rows without
//  a mark only give). MARKS, the NOTEBOOK, the DRIVERS and the UNDERSTANDINGS are pages of their own, each with ALL.
//  EVERYTHING is the old kit, exactly (new_game.c), and asks first: it cannot be taken back, and a debug run that
//  did not want it would have to start again.
//
//  The list waits for A and B to be let go before it reads a press (the user, 2026-10-11): the A that hurries the
//  message above it is still down when the list goes up, and it was giving the first row.
//
//  A script drives it (data/scripts/daemons_debug.inc), as the NOTEBOOK's lists are driven: DaemonsDebug_EventsChoose
//  puts the page up and hands the row back in VAR_RESULT, DaemonsDebug_EventsDo does it and leaves what it did in
//  gStringVar4. The list lives on the heap.

#if DAEMONS_DEBUG

enum { PG_EVENTS, PG_MARKS, PG_NOTEBOOK, PG_DRIVERS, PG_ROOTS, PG_SONGS, PG_YEAR, PG_FOLLOWER, PG_FEELINGS, PG_THREE, PG_SPIRITS, PG_COUNT };
enum { R_PAGE, R_GIVE, R_TOGGLE, R_ASK, R_VIEW, R_PICK, R_SCREEN };   // R_ASK gives, after a YES; R_VIEW only shows (T-431);
                                                            // R_PICK shows a party slot's THREE and picks it (T-454)
                                                            // R_SCREEN opens a screen of its own (T-452: ART C)

enum
{
    EV_EVERYTHING, EV_ROSTER, EV_EVERY_DAEMON, EV_STOCK,
    EV_OPENING, EV_SHOES, EV_INDEX, EV_OPUS, EV_SCHOOL, EV_TICKET, EV_FIR_KEY, EV_GROVES, EV_TEA, EV_GATES, EV_REVEAL, EV_RESOLVER,
    EV_INTERRUPT, EV_GOTO_POINTS, EV_GUIDE, EV_SUBTLE, EV_HERMETIC, EV_EUDAIMON, EV_SPELLS, EV_MENDED, EV_HORIZON, EV_GLOBAL_INDEX, EV_STREAM, EV_COMPANION, EV_INSTRUMENT,
    EV_GROVES_LIT, EV_LIGHT_NIGHTS, EV_OTHER_EDITION,                       // T-528
    EV_ORIGIN,                                                              // T-533
    EV_PROFILE,                                                             // T-816
    EV_SHADOW,                                                              // T-606
    EV_COMPASS, EV_COMPASS_READ,                                            // T-586
    EV_MARKS_ALL, EV_MARK1, EV_MARK8 = EV_MARK1 + 7,
    EV_NOTEBOOK, EV_NOTEBOOK_FULL,
    EV_DRIVERS_ALL, EV_DRIVER1, EV_DRIVER8 = EV_DRIVER1 + 7,
    EV_ROOTS_ALL, EV_ROOT1, EV_ROOT7 = EV_ROOT1 + 6, EV_INSIGHTS_AGAIN,
    EV_SONGS_ALL, EV_SONG1, EV_SONG8 = EV_SONG1 + PLAY_SONG_LEARNED_COUNT - 1, EV_NEXUS_LIT,   // T-417 P2
    EV_YEAR_ALL, EV_YEAR1, EV_YEAR12 = EV_YEAR1 + HOLIDAY_YEAR_LINE_COUNT - 1, EV_GIFTS_AGAIN,   // T-416
    EV_FOLLOWER, EV_FRIEND_0, EV_FRIEND_70, EV_FRIEND_150, EV_FRIEND_255,   // T-18
    EV_LEAD_SHINY,                                                          // T-18 P3
    EV_NEAR_SONG, EV_ASK_SING,                                              // T-596
    EV_FEEL_SLOT1, EV_FEEL_SLOT6 = EV_FEEL_SLOT1 + PARTY_SIZE - 1,            // T-431
    EV_FEEL_3H, EV_FEEL_12H, EV_FEEL_DAY, EV_FEEL_GLAD, EV_FEEL_MAD, EV_FEEL_SAD, EV_FEEL_AFRAID,
    EV_FEEL_COMPANIONSHIP, EV_FEEL_BELONGING, EV_FEEL_ENGAGEMENT, EV_FEEL_EXCITEMENT,   // T-849: ONE MIND's eight
    EV_FEEL_USE_ITEM,                                                       // T-433
    EV_CRYSTAL_AGAIN,                                                       // T-457
    EV_SOUNDING,                                                            // T-458
    EV_ITS_DREAM,                                                           // T-462
    EV_TRADE_IN, EV_LOAN_IN,                                                // T-473
    EV_GIFT_IN,                                                             // T-492
    EV_PAIR_PENGUIN, EV_PAIR_DOLPHIN, EV_PAIR_OTHER, EV_PAIR_LOAN,          // T-474
    EV_THREE_SLOT1, EV_THREE_SLOT6 = EV_THREE_SLOT1 + PARTY_SIZE - 1,         // T-454
    EV_THREE_CLOSURE, EV_THREE_ATTUNEMENT, EV_THREE_VOLTAGE, EV_THREE_AUTO,
    EV_SPIRIT_SLOT1, EV_SPIRIT_SLOT6 = EV_SPIRIT_SLOT1 + PARTY_SIZE - 1,       // T-519
    EV_SPIRIT_UP, EV_SPIRIT_DOWN, EV_SPIRIT_GOOD, EV_SPIRIT_MIDDLE, EV_SPIRIT_LOW, EV_SPIRIT_SURE,
    EV_COUNT_
};
STATIC_ASSERT(EV_COUNT_ <= 256, DbgRowArgIsOneByte);   // T-474: struct DbgRow's arg is a u8
STATIC_ASSERT(FLAG_ORIGIN_PAGE_1 == FLAG_ORIGIN_MOM_SAID + 1 && FLAG_ORIGIN_PAGE_9 == FLAG_ORIGIN_PAGE_1 + 8,
              OriginToldFlagsRunOn);                    // T-533: EV_ORIGIN clears them as one run

struct DbgRow { const u8 *name; u8 kind; u8 arg; };

//  T-395: each grove once arrived in (tools/gbagrove.py's FOUND flags), which opens its door in THE NEXUS.
static const u16 sGroveFound[] = {
    FLAG_ROUTE1_GROVE_FOUND,
    FLAG_VIRIDIAN_FOREST_GROVE_FOUND,
    FLAG_ROUTE24_GROVE_FOUND,
    FLAG_ROUTE25_GROVE_FOUND,
    FLAG_ROUTE11_GROVE_FOUND,
    FLAG_ROUTE8_GROVE_FOUND,
    FLAG_ROUTE13_GROVE_FOUND,
    FLAG_ONE_ISLAND_GROVE_FOUND,
    FLAG_TWO_ISLAND_GROVE_FOUND,
    FLAG_THREE_ISLAND_BERRY_FOREST_GROVE_FOUND,
    FLAG_FOUR_ISLAND_GROVE_FOUND,
    FLAG_FIVE_ISLAND_MEADOW_GROVE_FOUND,
    FLAG_SIX_ISLAND_WATER_PATH_GROVE_FOUND,
    FLAG_SEVEN_ISLAND_GROVE_FOUND,
};

static const u8 sName_Everything[]   = _("EVERYTHING (THE OLD KIT)");
static const u8 sName_Roster[]       = _("THE ROSTER (SIX, LV50)");
static const u8 sName_EveryDaemon[]  = _("EVERY DAEMON, INDEX + PORT");
static const u8 sName_Stock[]        = _("THE STOCK (POOL, MONEY)");
static const u8 sName_ArtC[]         = _("ART C: OLD / NEW >");      // T-452: DRAFT, the arm-C trial (daemons_debug_artc.c)
static const u8 sName_Opening[]      = _("THE OPENING, OVER");
static const u8 sName_Origin[]       = _("THE ORIGIN OF A DAEMON");   // T-533: the bedroom shelf's book
static const u8 sName_Shadow[]       = _("THE SPELL LEFT RUNNING");   // T-606: where INIT knelt
static const u8 sName_Shoes[]        = _("RUNNING SHOES");
static const u8 sName_Index[]        = _("THE INDEX");
static const u8 sName_Opus[]         = _("OPUS");
static const u8 sName_Marks[]        = _("MARKS >");
static const u8 sName_Notebook[]     = _("NOTEBOOK >");
static const u8 sName_School[]       = _("TEXTBOOK AND DIPLOMA");
#ifdef FIRERED
static const u8 sName_Instrument[]   = _("THE HARP");               // T-417: the edition's instrument
#else
static const u8 sName_Instrument[]   = _("THE FLUTE");
#endif
static const u8 sName_Ticket[]       = _("S.S. ANNE TICKET");
static const u8 sName_FirKey[]       = _("THE FIR IN ITS KEY");     // T-395
static const u8 sName_Profile[]      = _("THE PROFILE >");          // T-816
static const u8 sName_Compass[]      = _("DAVID'S COMPASS");        // T-586
static const u8 sName_CompassRead[]  = _("THE COMPASS, READ");      // T-586: its rose set, the needle settled
static const u8 sName_Groves[]       = _("EVERY GROVE FOUND");      // T-395: THE NEXUS's doors
static const u8 sName_Drivers[]      = _("DRIVERS >");
static const u8 sName_Tea[]          = _("TEA, FOR BRAZEN'S GUARDS");
static const u8 sName_Gates[]        = _("BRAZEN'S GATES OPEN");
static const u8 sName_Reveal[]       = _("REVEAL");
static const u8 sName_Resolver[]     = _("RESOLVER (HALFTONE)");
static const u8 sName_Interrupt[]    = _("INTERRUPT");
static const u8 sName_GotoPoints[]   = _("EVERY GOTO POINT");
static const u8 sName_Guide[]        = _("THE GUIDE");
static const u8 sName_Subtle[]       = _("THE SUBTLE LAYER");   // T-423
static const u8 sName_Hermetic[]     = _("THE HERMETIC LAYER"); // T-483: the flag a SYNC writes, and the book
static const u8 sName_Eudaimon[]     = _("THE EUDAIMON LAYER"); // T-519 item 2: the dawn half, its flag and the book
static const u8 sName_Mended[]       = _("MENDED");             // T-519 item 3: THE UNITY BOOK, at once (or the halves back)
static const u8 sName_Horizon[]      = _("THE HORIZON SAID");   // T-519 item 4: its once; off = unsaid, the twelve cast
static const u8 sName_GrovesLit[]    = _("EVERY GROVE LIT");    // T-528: the aurora taken, in all fourteen
static const u8 sName_LightNights[]  = _("NIGHTS OF LIGHT: ");  // T-528: + which -- A steps it
static const u8 sName_LightByDate[]  = _("BY THE DATE");
static const u8 sName_LightEvery[]   = _("EVERY NIGHT");
static const u8 sName_LightNone[]    = _("NONE");
static const u8 sName_OtherEdition[] = _("FROM THE OTHER SIDE"); // T-528 (f): the lead's met game the other edition's
static const u8 sName_Spells[]       = _("EVERY SPELL READ");   // T-483 (5): every fold's spell off the page
static const u8 sName_GlobalIndex[]  = _("GLOBAL INDEX");
static const u8 sName_CrystalAgain[] = _("CRYSTAL'S LINE AGAIN");   // T-457: at the receiver, once more
static const u8 sName_Sounding[]     = _("AWAY'S SIGNAL ");         // T-458: + the first AWAY daemon's, 0-3
static const u8 sName_SoundingNone[] = _("AWAY'S SIGNAL (NONE AWAY)");
static const u8 sName_ItsDream[]     = _("ITS DREAM ");             // T-462: + the image and night the next one fakes
static const u8 sName_ItsBroken[]    = _(", BROKEN");
static void DbgTradeArrives(u16 species, bool8 loan, u16 partner, bool8 gifted);   // T-473; T-474 the partner; T-492
static const u8 sName_TradeIn[]      = _("A TRADE ARRIVES");      // T-473: HAUNTER from another player, as a SYNC writes it
static const u8 sName_LoanIn[]       = _("A LOAN ARRIVES");       // T-473: KADABRA, borrowed -- it must not evolve
static const u8 sName_GiftIn[]       = _("A GIFT ARRIVES");       // T-492, DRAFT: MACHOKE given, nothing back; it evolves
static const u8 sName_PairPenguin[]  = _("PENGUIN FOR DOLPHIN");  // T-474, DRAFT: PENGUIN arrives traded for DOLPHIN
static const u8 sName_PairDolphin[]  = _("DOLPHIN FOR PENGUIN");  // T-474, DRAFT: and the reverse; both become PENPHIN
static const u8 sName_PairOther[]    = _("PENGUIN FOR ANOTHER");  // T-474, DRAFT: traded for RESPAWN -- it must not evolve
static const u8 sName_PairLoan[]     = _("PENGUIN LENT");         // T-474, DRAFT: for DOLPHIN, but a LOAN -- it must not evolve
static const u8 sName_ItsQuiet[]     = _(", QUIET");
static const u8 sName_ItsVivid[]     = _(", VIVID");
static const u8 sName_Roots[]        = _("UNDERSTANDINGS >");
static const u8 sName_Stream[]       = _("STREAM AND HEARSAY");
static const u8 sName_Companion[]    = _("COMPANION LINKED");
static const u8 sName_All[]          = _("ALL");
static const u8 sName_Mark1[] = _("SLATE (CAIRN)");
static const u8 sName_Mark2[] = _("SLOPE (BASIN)");
static const u8 sName_Mark3[] = _("SENSE (GAUGE)");
static const u8 sName_Mark4[] = _("FIT (TRELLIS)");
static const u8 sName_Mark5[] = _("SKEW (TILT)");
static const u8 sName_Mark6[] = _("FRAME (MATTE)");
static const u8 sName_Mark7[] = _("HEAT (ANNEAL)");
static const u8 sName_Mark8[] = _("TRUE (SCORN)");
static const u8 sName_TheNotebook[]  = _("THE NOTEBOOK, EMPTY");
static const u8 sName_EveryPage[]    = _("EVERY PAGE");
static const u8 sName_Driver1[] = _("PRUNE");
static const u8 sName_Driver2[] = _("GOTO");
static const u8 sName_Driver3[] = _("TRAVERSE");
static const u8 sName_Driver4[] = _("DISPLACE");
static const u8 sName_Driver5[] = _("VERBOSE");
static const u8 sName_Driver6[] = _("CRACK");
static const u8 sName_Driver7[] = _("ASCEND");
static const u8 sName_Driver8[] = _("DESCEND");
//  T-252: the understandings' names (the user, 2026-10-16), each with where it is arrived at.
static const u8 sName_Root1[] = _("STILL (TANOBY)");
static const u8 sName_Root2[] = _("NAMING (SCHOOL)");
static const u8 sName_Root3[] = _("NOTICE (READING)");
static const u8 sName_Root4[] = _("REFLECT (NOTES)");
static const u8 sName_Root5[] = _("STANCE (SCORN)");
static const u8 sName_Root6[] = _("MEND (RETURN)");
static const u8 sName_Root7[] = _("PRACTICE (GUIDE)");
static const u8 sName_InsightsAgain[] = _("LET INSIGHTS ARRIVE AGAIN");
//  T-417 P2: the SONGBOOK, each song learned or not (P4: taking one also forgets it was heard), and THE NEXUS's tree lit.
static const u8 sName_Songs[]    = _("SONGBOOK >");
static const u8 sName_Song0[]    = _("O CHRISTMAS TREE");
static const u8 sName_Song1[]    = _("TWELVE DAYS (SLATE)");
static const u8 sName_Song2[]    = _("REALIZATION (SLOPE)");
static const u8 sName_Song3[]    = _("FORGIVENESS (SENSE)");
static const u8 sName_Song4[]    = _("GUARDIAN (FIT)");
static const u8 sName_Song5[]    = _("HARMONY (SKEW)");
static const u8 sName_Song6[]    = _("CANVAS (FRAME)");
static const u8 sName_Song7[]    = _("REFLECTIONS (HEAT)");
static const u8 sName_NexusLit[] = _("THE NEXUS LIT");
//  T-416: THE YEAR, each line held or not, and the holidays' items to be given again (a new year, as far as they know).
static const u8 sName_Year[]       = _("THE YEAR >");
static const u8 sName_GiftsAgain[] = _("HOLIDAY GIFTS AGAIN");
//  T-18: the follower, and its lead's friendship set, to see the greying (T-424's curve).
static const u8 sName_Follower[]    = _("FOLLOWER >");
static const u8 sName_FollowerOn[]  = _("THE FOLLOWER (OPTIONS)");
static const u8 sName_Friend0[]     = _("LEAD FRIENDSHIP 0");
static const u8 sName_Friend70[]    = _("LEAD FRIENDSHIP 70");
static const u8 sName_Friend150[]   = _("LEAD FRIENDSHIP 150");
static const u8 sName_Friend255[]   = _("LEAD FRIENDSHIP 255");
static const u8 sName_LeadShiny[]   = _("LEAD SHINY");
static const u8 sName_NearSong[]    = _("LEAD NEAR ITS SONG (HUMS)");   // T-596: its part 240/255, a hum soon
static const u8 sName_AskSing[]     = _("ASK TO SING (AS IF A WIN)");   // T-596: it asks back in the field

static const u8 sName_Feelings[]    = _("FEELINGS >");               // T-431
static const u8 sName_Feel3H[]      = _("+3 HOURS (EVERY STAMP)");
static const u8 sName_Feel12H[]     = _("+12 HOURS (EVERY STAMP)");
static const u8 sName_FeelDay[]     = _("+1 DAY (EVERY STAMP)");
static const u8 sName_FeelGlad[]    = _("PUSH GLAD +3");             // T-849: a mood's points, the eight of ONE MIND
static const u8 sName_FeelMad[]     = _("PUSH MAD +3");
static const u8 sName_FeelSad[]     = _("PUSH SAD +3");
static const u8 sName_FeelAfraid[]  = _("PUSH AFRAID +3");
static const u8 sName_FeelCompany[] = _("PUSH COMPANIONSHIP +3");
static const u8 sName_FeelBelong[]  = _("PUSH BELONGING +3");
static const u8 sName_FeelEngage[]  = _("PUSH ENGAGEMENT +3");
static const u8 sName_FeelExcite[]  = _("PUSH EXCITEMENT +3");
static const u8 sName_FeelUseItem[] = _("USE THE ITEM ON SLOT 1");

static const u8 sName_Three[]        = _("THE THREE >");             // T-454
static const u8 sName_ThreeC[]       = _("> CLOSURE: AUTO, 0-4");
static const u8 sName_ThreeA[]       = _("> ATTUNEMENT: AUTO, 0-4");
static const u8 sName_ThreeV[]       = _("> VOLTAGE: AUTO, 0-4");
static const u8 sName_ThreeBook[]    = _("THE BOOK");                // T-454: the gate (FLAG_GOT_SUBTLE_LAYER)
static const u8 sName_ThreeBookHeld[] = _("+ THE BOOK HELD: IN EFFECT");
static const u8 sName_ThreeNotYet[]  = _("· NOT YET: THE BOOK");
static const u8 sName_ThreeAuto[]    = _("EVERY ONE AUTO AGAIN");   // T-433: gSpecialVar_ItemId, poked by the theatre

//  T-519: SPIRITS, the lead's class and lean set by hand, to film a crossing (it plays on the next step), the summary's
//  words, a refusal and a thanks (FOOD ALWAYS: the food's chances become certainties). Plain words, never the Greek.
static const u8 sName_Spirits[]      = _("SPIRITS >");
static const u8 sName_SpiritUp[]     = _("LEAD: ONE STEP UP");
static const u8 sName_SpiritDown[]   = _("LEAD: ONE STEP DOWN");
static const u8 sName_SpiritGood[]   = _("LEAD: IN GOOD SPIRITS");
static const u8 sName_SpiritMiddle[] = _("LEAD: AS IT IS");
static const u8 sName_SpiritLow[]    = _("LEAD: IN LOW SPIRITS");
static const u8 sName_SpiritSure[]   = _("FOOD ALWAYS REFUSED/THANKED");

//  THE STORY'S ORDER: the opening, the book on the bedroom shelf, the shoes and the INDEX, OPUS on THE REPO's shelf,
//  then CAIRN's MARK and NOTEBOOK, the school, the ship, the DRIVERS, BRAZEN's tea and REVEAL, HALFTONE (and the book on
//  its top floor), the sleeper, the GUIDE, and last what only the end of the game gives.
static const struct DbgRow sRows_Events[] = {
    { sName_Everything,  R_ASK,    EV_EVERYTHING },
    { sName_Roster,      R_GIVE,   EV_ROSTER },
    { sName_EveryDaemon, R_GIVE,   EV_EVERY_DAEMON },
    { sName_ArtC,        R_SCREEN, 0 },               // T-452: the 28 arm C redrew, old then new
    { sName_Stock,       R_GIVE,   EV_STOCK },
    { sName_Profile,     R_GIVE,   EV_PROFILE },      // T-816: CORPUS's tenth floor, with a file on slot 1 or as it is
    { sName_Opening,     R_GIVE,   EV_OPENING },
    { sName_Origin,      R_TOGGLE, EV_ORIGIN },       // T-533: its sections follow the UNDERSTANDINGS (and the 8th MARK)
    { sName_Shoes,       R_TOGGLE, EV_SHOES },
    { sName_Index,       R_TOGGLE, EV_INDEX },
    { sName_Opus,        R_TOGGLE, EV_OPUS },
    { sName_Marks,       R_PAGE,   PG_MARKS },
    { sName_Notebook,    R_PAGE,   PG_NOTEBOOK },
    { sName_School,      R_TOGGLE, EV_SCHOOL },
    { sName_Instrument,  R_TOGGLE, EV_INSTRUMENT },   // T-417: CONTENT's HARP comes at the school
    { sName_Songs,       R_PAGE,   PG_SONGS },        // T-417 P2
    { sName_Ticket,      R_TOGGLE, EV_TICKET },
    { sName_FirKey,      R_TOGGLE, EV_FIR_KEY },
    { sName_Compass,     R_TOGGLE, EV_COMPASS },      // T-586: from DAVID at the porthole
    { sName_CompassRead, R_TOGGLE, EV_COMPASS_READ }, // T-586: a grove's fir then lands by its own NEXUS tree
    { sName_Groves,      R_TOGGLE, EV_GROVES },
    { sName_Drivers,     R_PAGE,   PG_DRIVERS },
    { sName_Tea,         R_TOGGLE, EV_TEA },
    { sName_Gates,       R_TOGGLE, EV_GATES },
    { sName_Reveal,      R_TOGGLE, EV_REVEAL },
    { sName_Resolver,    R_TOGGLE, EV_RESOLVER },
    { sName_Interrupt,   R_TOGGLE, EV_INTERRUPT },
    { sName_Shadow,      R_TOGGLE, EV_SHADOW },       // T-606: on the tower's top floor, once INIT has gone home
    { sName_GotoPoints,  R_TOGGLE, EV_GOTO_POINTS },
    { sName_Guide,       R_TOGGLE, EV_GUIDE },
    { sName_Subtle,      R_TOGGLE, EV_SUBTLE },
    { sName_Hermetic,    R_TOGGLE, EV_HERMETIC },     // T-483
    { sName_Eudaimon,    R_TOGGLE, EV_EUDAIMON },     // T-519 item 2
    { sName_Spells,      R_TOGGLE, EV_SPELLS },       // T-483 (5): the SPELLBOOK's needs the book as well
    { sName_Mended,      R_TOGGLE, EV_MENDED },       // T-519 item 3: both halves found and mended, or unmended
    { sName_Horizon,     R_TOGGLE, EV_HORIZON },      // T-519 item 4
    { sName_GrovesLit,   R_TOGGLE, EV_GROVES_LIT },   // T-528: every grove has taken the aurora's light
    { sName_LightNights, R_GIVE,   EV_LIGHT_NIGHTS }, // T-528: A steps it -- by the date, every night, none
    { sName_OtherEdition, R_TOGGLE, EV_OTHER_EDITION }, // T-528 (f): with MENDED, the conjugate light
    { sName_GlobalIndex, R_TOGGLE, EV_GLOBAL_INDEX },
    { sName_CrystalAgain, R_GIVE,  EV_CRYSTAL_AGAIN },   // T-457
    { sName_Sounding,    R_GIVE,   EV_SOUNDING },     // T-458: A steps it 0, 1, 2, 3, 0 (the companion's job, faked)
    { sName_ItsDream,    R_GIVE,   EV_ITS_DREAM },    // T-462: a SYNC's new dream (the companion's job, faked); it
                                                      //   arrives on the next step, and A again brings the next one
    { sName_TradeIn,     R_GIVE,   EV_TRADE_IN },     // T-473: a trade the companion wrote, finished at once (the
    { sName_LoanIn,      R_GIVE,   EV_LOAN_IN },      //   line on the next step); a TRADE CENTER-free way to test it
    { sName_GiftIn,      R_GIVE,   EV_GIFT_IN },      // T-492: GIFTED with TRADED_IN, partner 0, as C-223 writes it
    { sName_PairPenguin, R_GIVE,   EV_PAIR_PENGUIN }, // T-474: the pair trade, as a SYNC writes it (the partner
    { sName_PairDolphin, R_GIVE,   EV_PAIR_DOLPHIN }, //   species in 0x1E's bits 2-10); only the pair evolves
    { sName_PairOther,   R_GIVE,   EV_PAIR_OTHER },
    { sName_PairLoan,    R_GIVE,   EV_PAIR_LOAN },
    { sName_Roots,       R_PAGE,   PG_ROOTS },
    { sName_Year,        R_PAGE,   PG_YEAR },         // T-416
    { sName_Follower,    R_PAGE,   PG_FOLLOWER },     // T-18
    { sName_Feelings,    R_PAGE,   PG_FEELINGS },     // T-431
    { sName_Three,       R_PAGE,   PG_THREE },        // T-454
    { sName_Spirits,     R_PAGE,   PG_SPIRITS },      // T-519
    { sName_Stream,      R_GIVE,   EV_STREAM },
    { sName_Companion,   R_TOGGLE, EV_COMPANION },
};
static const struct DbgRow sRows_Marks[] = {
    { sName_All, R_TOGGLE, EV_MARKS_ALL },
    { sName_Mark1, R_TOGGLE, EV_MARK1 + 0 }, { sName_Mark2, R_TOGGLE, EV_MARK1 + 1 },
    { sName_Mark3, R_TOGGLE, EV_MARK1 + 2 }, { sName_Mark4, R_TOGGLE, EV_MARK1 + 3 },
    { sName_Mark5, R_TOGGLE, EV_MARK1 + 4 }, { sName_Mark6, R_TOGGLE, EV_MARK1 + 5 },
    { sName_Mark7, R_TOGGLE, EV_MARK1 + 6 }, { sName_Mark8, R_TOGGLE, EV_MARK1 + 7 },
};
static const struct DbgRow sRows_Notebook[] = {
    { sName_TheNotebook, R_TOGGLE, EV_NOTEBOOK },
    { sName_EveryPage,   R_GIVE,   EV_NOTEBOOK_FULL },
};
static const struct DbgRow sRows_Drivers[] = {
    { sName_All, R_TOGGLE, EV_DRIVERS_ALL },
    { sName_Driver1, R_TOGGLE, EV_DRIVER1 + 0 }, { sName_Driver2, R_TOGGLE, EV_DRIVER1 + 1 },
    { sName_Driver3, R_TOGGLE, EV_DRIVER1 + 2 }, { sName_Driver4, R_TOGGLE, EV_DRIVER1 + 3 },
    { sName_Driver5, R_TOGGLE, EV_DRIVER1 + 4 }, { sName_Driver6, R_TOGGLE, EV_DRIVER1 + 5 },
    { sName_Driver7, R_TOGGLE, EV_DRIVER1 + 6 }, { sName_Driver8, R_TOGGLE, EV_DRIVER1 + 7 },
};
static const struct DbgRow sRows_Roots[] = {
    { sName_All, R_TOGGLE, EV_ROOTS_ALL },
    { sName_Root1, R_TOGGLE, EV_ROOT1 + 0 }, { sName_Root2, R_TOGGLE, EV_ROOT1 + 1 },
    { sName_Root3, R_TOGGLE, EV_ROOT1 + 2 }, { sName_Root4, R_TOGGLE, EV_ROOT1 + 3 },
    { sName_Root5, R_TOGGLE, EV_ROOT1 + 4 }, { sName_Root6, R_TOGGLE, EV_ROOT1 + 5 },
    { sName_Root7, R_TOGGLE, EV_ROOT1 + 6 },
    { sName_InsightsAgain, R_GIVE, EV_INSIGHTS_AGAIN },
};

static const struct DbgRow sRows_Songs[] = {
    { sName_All, R_TOGGLE, EV_SONGS_ALL },
    { sName_Song0, R_TOGGLE, EV_SONG1 + 0 }, { sName_Song1, R_TOGGLE, EV_SONG1 + 1 },
    { sName_Song2, R_TOGGLE, EV_SONG1 + 2 }, { sName_Song3, R_TOGGLE, EV_SONG1 + 3 },
    { sName_Song4, R_TOGGLE, EV_SONG1 + 4 }, { sName_Song5, R_TOGGLE, EV_SONG1 + 5 },
    { sName_Song6, R_TOGGLE, EV_SONG1 + 6 }, { sName_Song7, R_TOGGLE, EV_SONG1 + 7 },
    { sName_NexusLit, R_TOGGLE, EV_NEXUS_LIT },
};

static const struct DbgRow sRows_Year[] = {
    { sName_All, R_TOGGLE, EV_YEAR_ALL },
    { gYearTitle_Rollover,        R_TOGGLE, EV_YEAR1 + 0 },  { gYearTitle_EvenLightSpring, R_TOGGLE, EV_YEAR1 + 1 },
    { gYearTitle_EvenLightAutumn, R_TOGGLE, EV_YEAR1 + 2 },  { gYearTitle_DawnVigil,       R_TOGGLE, EV_YEAR1 + 3 },
    { gYearTitle_FirstFrost,      R_TOGGLE, EV_YEAR1 + 4 },  { gYearTitle_DenDay,          R_TOGGLE, EV_YEAR1 + 5 },
    { gYearTitle_FledglingDay,    R_TOGGLE, EV_YEAR1 + 6 },  { gYearTitle_LanternNights,   R_TOGGLE, EV_YEAR1 + 7 },
    { gYearTitle_ScienceFair,     R_TOGGLE, EV_YEAR1 + 8 },  { gYearTitle_TruceDay,        R_TOGGLE, EV_YEAR1 + 9 },
    { gYearTitle_MarigoldDays,    R_TOGGLE, EV_YEAR1 + 10 }, { gYearTitle_GivingThanks,    R_TOGGLE, EV_YEAR1 + 11 },
    { sName_GiftsAgain, R_GIVE, EV_GIFTS_AGAIN },
};

static const struct DbgRow sRows_Follower[] = {
    { sName_FollowerOn, R_TOGGLE, EV_FOLLOWER },
    { sName_Friend0,    R_GIVE,   EV_FRIEND_0 },
    { sName_Friend70,   R_GIVE,   EV_FRIEND_70 },
    { sName_Friend150,  R_GIVE,   EV_FRIEND_150 },
    { sName_Friend255,  R_GIVE,   EV_FRIEND_255 },
    { sName_LeadShiny,  R_TOGGLE, EV_LEAD_SHINY },
    { sName_NearSong,   R_GIVE,   EV_NEAR_SONG },    // T-596
    { sName_AskSing,    R_GIVE,   EV_ASK_SING },
};

//  T-431 P1: each party daemon's feelings as they are now (faded), friendship beside them, and the clock pushed on.
static const struct DbgRow sRows_Feelings[] = {
    { NULL, R_VIEW, EV_FEEL_SLOT1 + 0 }, { NULL, R_VIEW, EV_FEEL_SLOT1 + 1 }, { NULL, R_VIEW, EV_FEEL_SLOT1 + 2 },
    { NULL, R_VIEW, EV_FEEL_SLOT1 + 3 }, { NULL, R_VIEW, EV_FEEL_SLOT1 + 4 }, { NULL, R_VIEW, EV_FEEL_SLOT1 + 5 },
    { sName_Feel3H,     R_GIVE, EV_FEEL_3H },
    { sName_Feel12H,    R_GIVE, EV_FEEL_12H },
    { sName_FeelDay,    R_GIVE, EV_FEEL_DAY },
    { sName_FeelGlad,   R_GIVE, EV_FEEL_GLAD },
    { sName_FeelMad,    R_GIVE, EV_FEEL_MAD },
    { sName_FeelSad,    R_GIVE, EV_FEEL_SAD },
    { sName_FeelAfraid, R_GIVE, EV_FEEL_AFRAID },
    { sName_FeelCompany, R_GIVE, EV_FEEL_COMPANIONSHIP },
    { sName_FeelBelong, R_GIVE, EV_FEEL_BELONGING },
    { sName_FeelEngage, R_GIVE, EV_FEEL_ENGAGEMENT },
    { sName_FeelExcite, R_GIVE, EV_FEEL_EXCITEMENT },
    { sName_FeelUseItem, R_GIVE, EV_FEEL_USE_ITEM },
};

//  T-454: each party slot's THREE as the next battle would start them (A picks the slot, marked >), and the picked
//  slot's three set by hand for the battles after (AUTO, 0..4, AUTO). In a battle they move from there. The first
//  row is the gate: NOT YET until THE SUBTLE LAYER is held (A gives or takes the book), the values shown either way.
static const struct DbgRow sRows_Three[] = {
    { sName_ThreeBook,  R_TOGGLE, EV_SUBTLE },
    { NULL, R_PICK, EV_THREE_SLOT1 + 0 }, { NULL, R_PICK, EV_THREE_SLOT1 + 1 }, { NULL, R_PICK, EV_THREE_SLOT1 + 2 },
    { NULL, R_PICK, EV_THREE_SLOT1 + 3 }, { NULL, R_PICK, EV_THREE_SLOT1 + 4 }, { NULL, R_PICK, EV_THREE_SLOT1 + 5 },
    { sName_ThreeC,     R_GIVE, EV_THREE_CLOSURE },
    { sName_ThreeA,     R_GIVE, EV_THREE_ATTUNEMENT },
    { sName_ThreeV,     R_GIVE, EV_THREE_VOLTAGE },
    { sName_ThreeAuto,  R_GIVE, EV_THREE_AUTO },
};

//  T-519: each party slot's SPIRITS (class and lean, the ladder in daemons_spirits.c), and the lead's set by hand.
static const struct DbgRow sRows_Spirits[] = {
    { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 0 }, { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 1 }, { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 2 },
    { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 3 }, { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 4 }, { NULL, R_VIEW, EV_SPIRIT_SLOT1 + 5 },
    { sName_SpiritUp,     R_GIVE,   EV_SPIRIT_UP },
    { sName_SpiritDown,   R_GIVE,   EV_SPIRIT_DOWN },
    { sName_SpiritGood,   R_GIVE,   EV_SPIRIT_GOOD },
    { sName_SpiritMiddle, R_GIVE,   EV_SPIRIT_MIDDLE },
    { sName_SpiritLow,    R_GIVE,   EV_SPIRIT_LOW },
    { sName_SpiritSure,   R_TOGGLE, EV_SPIRIT_SURE },
};

static const struct { const struct DbgRow *rows; u8 count; } sPages[PG_COUNT] = {
    [PG_EVENTS]   = { sRows_Events,   ARRAY_COUNT(sRows_Events) },
    [PG_MARKS]    = { sRows_Marks,    ARRAY_COUNT(sRows_Marks) },
    [PG_NOTEBOOK] = { sRows_Notebook, ARRAY_COUNT(sRows_Notebook) },
    [PG_DRIVERS]  = { sRows_Drivers,  ARRAY_COUNT(sRows_Drivers) },
    [PG_ROOTS]    = { sRows_Roots,    ARRAY_COUNT(sRows_Roots) },
    [PG_SONGS]    = { sRows_Songs,    ARRAY_COUNT(sRows_Songs) },
    [PG_YEAR]     = { sRows_Year,     ARRAY_COUNT(sRows_Year) },
    [PG_FOLLOWER] = { sRows_Follower, ARRAY_COUNT(sRows_Follower) },
    [PG_FEELINGS] = { sRows_Feelings, ARRAY_COUNT(sRows_Feelings) },
    [PG_THREE]    = { sRows_Three,    ARRAY_COUNT(sRows_Three) },
    [PG_SPIRITS]  = { sRows_Spirits,  ARRAY_COUNT(sRows_Spirits) },
};

static const u8 sText_Title_Events[] = _("GAME EVENTS, in story order.\nA gives or takes. + held, · not.");
static const u8 sText_Title_Marks[] = _("MARKS: each leader beaten, its\nMARK held. B goes back.");
static const u8 sText_Title_Notebook[] = _("NOTEBOOK: empty, or every page.\nB goes back.");
static const u8 sText_Title_Drivers[] = _("DRIVERS: held in the TOOLKIT,\nwhich is enough. B goes back.");
static const u8 sText_Title_Roots[] = _("UNDERSTANDINGS, each with what\nit needs. B goes back.");
static const u8 sText_Title_Songs[] = _("SONGBOOK: each song learned.\nB goes back.");
static const u8 sText_Title_Year[] = _("THE YEAR: each line arrived.\nB goes back.");
static const u8 sText_Title_Follower[] = _("FOLLOWER: on or off, and the\nlead's friendship. B goes back.");
static const u8 sText_Title_Feelings[] = _("FEELINGS now: G M S C, F friend-\nship. · never set. B goes back.");
static const u8 sText_Title_Three[] = _("THE THREE, as a battle starts. A\npicks; ! set by hand. B goes back.");
static const u8 sText_Title_Spirits[] = _("SPIRITS: a crossing plays on the\nnext step. B goes back.");   // T-519
static const u8 *const sTitles[PG_COUNT] = {
    sText_Title_Events, sText_Title_Marks, sText_Title_Notebook, sText_Title_Drivers, sText_Title_Roots,
    sText_Title_Songs, sText_Title_Year, sText_Title_Follower, sText_Title_Feelings, sText_Title_Three,
    sText_Title_Spirits,
};
static const u8 sText_Given[] = _("{STR_VAR_1}: given.");
static const u8 sText_Taken[] = _("{STR_VAR_1}: taken away.");
static const u8 sText_Ask[] = _("{STR_VAR_1}:\nit cannot be taken back. Give it?");
static const u8 sText_NotGiven[] = _("{STR_VAR_1}: not given.");
static const u8 sMark_Held[] = _("+ ");
static const u8 sMark_Not[]  = _("· ");
static const u8 sMark_Give[] = _("  ");

#define DBG_BACK  0x7E
#define DBG_CLOSE 0x7F
#define DBG_MAX_SHOWN 6
#define DBG_LABEL 32

static EWRAM_DATA u8 sPage = 0;
static EWRAM_DATA u16 sScroll[PG_COUNT] = {0};
static EWRAM_DATA u16 sRow[PG_COUNT] = {0};
static EWRAM_DATA struct ListMenuItem *sItems = NULL;
static EWRAM_DATA u8 *sLabels = NULL;
static EWRAM_DATA u16 sArrowScroll = 0;

//  ---------------------------------------------------------------- what each event is

static const u16 sMarkLeaders[8][2] = {
    { FLAG_DEFEATED_BROCK,    TRAINER_LEADER_BROCK },
    { FLAG_DEFEATED_MISTY,    TRAINER_LEADER_MISTY },
    { FLAG_DEFEATED_LT_SURGE, TRAINER_LEADER_LT_SURGE },
    { FLAG_DEFEATED_ERIKA,    TRAINER_LEADER_ERIKA },
    { FLAG_DEFEATED_KOGA,     TRAINER_LEADER_KOGA },
    { FLAG_DEFEATED_SABRINA,  TRAINER_LEADER_SABRINA },
    { FLAG_DEFEATED_BLAINE,   TRAINER_LEADER_BLAINE },
    { FLAG_DEFEATED_LEADER_GIOVANNI, TRAINER_LEADER_GIOVANNI },
};

//  Each understanding with the two things book_reader.c's DaemonsArriveAtUnderstandings asks for (the FIRST is set
//  by its own script and needs nothing). Taking one away takes its conditions too, or the next map load would bring
//  it straight back -- SCORN's is beating him, so taking it takes the eighth MARK.
static const u16 sRoots[7][3] = {
    { FLAG_UNDERSTANDING_FIRST,   0, 0 },
    { FLAG_UNDERSTANDING_SCHOOL,  FLAG_SCHOOL_GOT_TEXTBOOK, FLAG_GOT_DIPLOMA },
    { FLAG_UNDERSTANDING_READING, FLAG_GOT_DIPLOMA, FLAG_GOT_REVEAL },
    { FLAG_UNDERSTANDING_NOTES,   FLAG_NOTEBOOK_RUN_FATAL, FLAG_NOTEBOOK_FILE_COMPLETE },
    { FLAG_UNDERSTANDING_SCORN,   FLAG_BADGE08_GET, FLAG_DEFEATED_LEADER_GIOVANNI },
    { FLAG_UNDERSTANDING_RETURN,  FLAG_TY_GAVE_PAYLOAD, FLAG_CRYSTAL_READ_PAYLOAD },
    { FLAG_UNDERSTANDING_GUIDE,   FLAG_GOT_GUIDE, FLAG_GUIDE_READ },
};

static const u16 sInsights[7] = {
    FLAG_INSIGHT_DILIGENCE, FLAG_INSIGHT_CHASTITY, FLAG_INSIGHT_CHARITY, FLAG_INSIGHT_KINDNESS,
    FLAG_INSIGHT_TEMPERANCE, FLAG_INSIGHT_FORGIVENESS, FLAG_INSIGHT_HUMILITY,
};

static void SetFlag(u16 flag, bool8 on)
{
    if (flag == 0)
        return;
    if (on)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static void SetItem(u16 item, bool8 on)
{
    if (on && !CheckBagHasItem(item, 1))
        AddBagItem(item, 1);
    else if (!on && CheckBagHasItem(item, 1))
        RemoveBagItem(item, 1);
}

static bool8 MarkHeld(u8 i)
{
    return FlagGet(FLAG_BADGE01_GET + i);
}

static void SetMark(u8 i, bool8 on)
{
    SetFlag(FLAG_BADGE01_GET + i, on);
    SetFlag(sMarkLeaders[i][0], on);
    SetFlag(TRAINER_FLAGS_START + sMarkLeaders[i][1], on);
    if (on)
        TeachyTvMarkEveryUnlockedShowAsTold();   // a STREAM show per MARK, as the kit does, without eight announcements
}

static void SetRoot(u8 i, bool8 on)
{
    if (on && i == 1)
    {
        SetItem(ITEM_TEXTBOOK, TRUE);
        SetItem(ITEM_DIPLOMA, TRUE);
    }
    if (on && i == 2)
        SetItem(ITEM_DIPLOMA, TRUE);
    if (on && i == 6)
        SetItem(ITEM_GUIDE, TRUE);
    if (i == 4)
        SetMark(7, on);
    SetFlag(sRoots[i][1], on);
    SetFlag(sRoots[i][2], on);
    SetFlag(sRoots[i][0], on);
}

//  T-18: the daemon that follows (the first not an egg, HALTED or AWAY), or nobody.
static void SetLeadFriendship(u8 value)
{
    s8 slot = Follower_LeadSlot();

    if (slot >= 0)
        SetMonData(&gPlayerParty[slot], MON_DATA_FRIENDSHIP, &value);
}

//  T-18 P3: the lead made shiny (or not) by its OT ID, which is half of what decides it: the secret id set so the four
//  halves XOR to 0, or the player's own id back. (A shiny made here reads as traded to the BOUND line: DEBUG only.)
static void SetLeadShiny(bool8 on)
{
    s8 slot = Follower_LeadSlot();
    struct BoxPokemon *box;
    u32 pid, otId, i;

    if (slot < 0)
        return;
    pid = GetMonData(&gPlayerParty[slot], MON_DATA_PERSONALITY);
    otId = gSaveBlock2Ptr->playerTrainerId[0] | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
         | (gSaveBlock2Ptr->playerTrainerId[2] << 16) | (gSaveBlock2Ptr->playerTrainerId[3] << 24);
    if (on)
        otId = (otId & 0xFFFF) | (((otId & 0xFFFF) ^ (pid >> 16) ^ (pid & 0xFFFF)) << 16);
    else if ((((otId >> 16) ^ (otId & 0xFFFF) ^ (pid >> 16) ^ (pid & 0xFFFF)) & 0xFFFF) < SHINY_ODDS)
        otId ^= 0x80000;   // the player's own id would be shiny for this one: not any more
    // The OT ID is half the key the daemon is encrypted with, and SetMonData does not re-encrypt for it: so swap the
    // key on the twelve secure words by hand (the checksum is over the plain words, so it holds).
    box = &gPlayerParty[slot].box;
    for (i = 0; i < ARRAY_COUNT(box->secure.raw); i++)
        box->secure.raw[i] ^= box->otId ^ otId;
    box->otId = otId;
}

static bool8 IsHeld(u8 ev)
{
    u32 i;

    switch (ev)
    {
    case EV_SHOES:        return FlagGet(FLAG_SYS_B_DASH);
    case EV_SPIRIT_SURE:  return Spirits_DebugSure();   // T-519: not a flag -- the debug's own, lost at a reset
    case EV_INDEX:        return FlagGet(FLAG_SYS_POKEDEX_GET);
    case EV_OPUS:         return FlagGet(FLAG_GOT_OPUS);
    case EV_SCHOOL:       return FlagGet(FLAG_GOT_DIPLOMA);
    case EV_TICKET:       return FlagGet(FLAG_GOT_SS_TICKET);
    case EV_FIR_KEY:      return FlagGet(FLAG_FIR_IN_KEY);
    case EV_COMPASS:      return CheckBagHasItem(ITEM_COMPASS, 1);     // T-586
    case EV_COMPASS_READ: return FlagGet(FLAG_COMPASS_READ);
    case EV_GROVES:
        for (i = 0; i < ARRAY_COUNT(sGroveFound); i++)
            if (!FlagGet(sGroveFound[i]))
                return FALSE;
        return TRUE;
    case EV_TEA:          return CheckBagHasItem(ITEM_TEA, 1);
    case EV_GATES:        return VarGet(VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES) != 0;
    case EV_REVEAL:       return FlagGet(FLAG_GOT_REVEAL);
    case EV_RESOLVER:     return CheckBagHasItem(ITEM_SILPH_SCOPE, 1);
    case EV_INTERRUPT:    return CheckBagHasItem(ITEM_POKE_FLUTE, 1);
    case EV_GOTO_POINTS:  return FlagGet(FLAG_WORLD_MAP_BIRTH_ISLAND_EXTERIOR);
    case EV_GUIDE:        return FlagGet(FLAG_GOT_GUIDE);
    case EV_SUBTLE:       return FlagGet(FLAG_GOT_SUBTLE_LAYER);
    case EV_HERMETIC:     return FlagGet(FLAG_GOT_HERMETIC_LAYER);
    case EV_EUDAIMON:     return FlagGet(FLAG_GOT_EUDAIMON_LAYER);
    case EV_ORIGIN:       return FlagGet(FLAG_GOT_ORIGIN_BOOK);        // T-533
    case EV_SHADOW:       return FlagGet(FLAG_GOT_SHADOW_BOOK);        // T-606
    case EV_SPELLS:       return VarGet(VAR_SPELLS_KNOWN) == 0x7FFF;   // every SPELL_* bit (1 << SPELL_COUNT) - 1
    case EV_MENDED:       return FlagGet(FLAG_UNITY_MENDED);
    case EV_GROVES_LIT:   return Aurora_DebugAllLit();
    case EV_OTHER_EDITION: return Aurora_PartyFromOtherEdition();
    case EV_HORIZON:      return (VarGet(VAR_SPELLS_CAST) >> SPELL_HORIZON) & 1;
#ifdef FIRERED
    case EV_INSTRUMENT:   return CheckBagHasItem(ITEM_HARP, 1);    // T-417: the edition's instrument
#else
    case EV_INSTRUMENT:   return CheckBagHasItem(ITEM_FLUTE, 1);
#endif
    case EV_GLOBAL_INDEX: return IsNationalPokedexEnabled();
    case EV_COMPANION:    return FlagGet(FLAG_COMPANION_LINKED);
    case EV_FOLLOWER:     return !FlagGet(FLAG_FOLLOWER_OFF);
    case EV_LEAD_SHINY:   return Follower_LeadSlot() >= 0 && IsMonShiny(&gPlayerParty[Follower_LeadSlot()]);
    case EV_NOTEBOOK:     return FlagGet(FLAG_GOT_NOTEBOOK);
    case EV_MARKS_ALL:
        for (i = 0; i < 8; i++)
            if (!MarkHeld(i))
                return FALSE;
        return TRUE;
    case EV_DRIVERS_ALL:
        for (i = 0; i < 8; i++)
            if (!CheckBagHasItem(ITEM_HM01 + i, 1))
                return FALSE;
        return TRUE;
    case EV_ROOTS_ALL:
        for (i = 0; i < 7; i++)
            if (!FlagGet(sRoots[i][0]))
                return FALSE;
        return TRUE;
    case EV_SONGS_ALL:
        for (i = 0; i < PLAY_SONG_LEARNED_COUNT; i++)
            if (!FlagGet(FLAG_SONG_FIR + i))
                return FALSE;
        return TRUE;
    case EV_NEXUS_LIT:    return FlagGet(FLAG_NEXUS_LIT);
    case EV_YEAR_ALL:
        for (i = 0; i < HOLIDAY_YEAR_LINE_COUNT; i++)
            if (!DaemonsHolidays_DebugLineHeld(i))
                return FALSE;
        return TRUE;
    }
    if (ev >= EV_YEAR1 && ev <= EV_YEAR12)
        return DaemonsHolidays_DebugLineHeld(ev - EV_YEAR1);
    if (ev >= EV_SONG1 && ev <= EV_SONG8)
        return FlagGet(FLAG_SONG_FIR + (ev - EV_SONG1));
    if (ev >= EV_MARK1 && ev <= EV_MARK8)
        return MarkHeld(ev - EV_MARK1);
    if (ev >= EV_DRIVER1 && ev <= EV_DRIVER8)
        return CheckBagHasItem(ITEM_HM01 + (ev - EV_DRIVER1), 1);
    if (ev >= EV_ROOT1 && ev <= EV_ROOT7)
        return FlagGet(sRoots[ev - EV_ROOT1][0]);
    return FALSE;
}

static void Apply(u8 ev, bool8 on)
{
    u32 i;

    switch (ev)
    {
    case EV_EVERYTHING:   DaemonsDebug_GrantTestKit(); return;
    case EV_ROSTER:       DaemonsDebug_GiveRoster(); return;
    case EV_EVERY_DAEMON: DaemonsDebug_FillIndexAndPort(); FlagSet(FLAG_SYS_POKEDEX_GET); return;
    case EV_STOCK:        DaemonsDebug_GiveStock(); return;
    case EV_OPENING:      DaemonsDebug_FinishOpening(); return;
    case EV_SHOES:        SetFlag(FLAG_SYS_B_DASH, on); return;
    case EV_INDEX:        SetFlag(FLAG_SYS_POKEDEX_GET, on); return;
    case EV_OPUS:         SetFlag(FLAG_GOT_OPUS, on); SetItem(ITEM_OPUS, on); return;
    case EV_SCHOOL:
        SetFlag(FLAG_SCHOOL_GOT_TEXTBOOK, on); SetFlag(FLAG_GOT_DIPLOMA, on);
        SetItem(ITEM_TEXTBOOK, on); SetItem(ITEM_DIPLOMA, on);
        return;
    case EV_TICKET:       SetFlag(FLAG_GOT_SS_TICKET, on); SetItem(ITEM_SS_TICKET, on); return;
    case EV_COMPASS:      SetItem(ITEM_COMPASS, on); return;           // T-586
    case EV_COMPASS_READ: SetFlag(FLAG_COMPASS_READ, on); return;
    case EV_FIR_KEY:
        SetFlag(FLAG_NOTEBOOK_LOOSE_KEY, on); SetFlag(FLAG_FIR_IN_KEY, on); SetFlag(FLAG_HIDE_FIR_UNKEYED, !on);
        return;
    case EV_GROVES:
        for (i = 0; i < ARRAY_COUNT(sGroveFound); i++)
            SetFlag(sGroveFound[i], on);
        return;
    case EV_TEA:          SetItem(ITEM_TEA, on); return;
    case EV_GATES:
        if (on)
            DaemonsDebug_OpenBrazenGates();
        else
            VarSet(VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES, 0);
        return;
    case EV_REVEAL:       SetFlag(FLAG_GOT_REVEAL, on); return;
    case EV_RESOLVER:     SetItem(ITEM_SILPH_SCOPE, on); return;
    case EV_INTERRUPT:    SetFlag(FLAG_GOT_POKE_FLUTE, on); SetItem(ITEM_POKE_FLUTE, on); return;
    case EV_GOTO_POINTS:  DaemonsDebug_EveryGotoPoint(on); return;
    case EV_GUIDE:        SetFlag(FLAG_GOT_GUIDE, on); SetItem(ITEM_GUIDE, on); return;
    case EV_SUBTLE:       SetFlag(FLAG_GOT_SUBTLE_LAYER, on); SetItem(ITEM_SUBTLE_LAYER, on); return;
    case EV_SPELLS:       Spellbook_DebugAll(on); return;
    case EV_MENDED:       Mending_DebugSet(on); return;
    case EV_GROVES_LIT:   Aurora_DebugLightAll(on); return;
    case EV_LIGHT_NIGHTS: gAuroraDebugNights = (gAuroraDebugNights + 1) % 3; return;
    case EV_OTHER_EDITION: Aurora_DebugOtherEdition(on); return;
    case EV_HORIZON:      // said, or unsaid with the twelve (and the witching hour) marked cast, so it can be said again
        VarSet(VAR_SPELLS_CAST, on ? VarGet(VAR_SPELLS_CAST) | (1 << SPELL_HORIZON) : (1 << SPELL_HORIZON) - 1);
        return;
    case EV_EUDAIMON:     SetFlag(FLAG_GOT_EUDAIMON_LAYER, on); SetItem(ITEM_EUDAIMON_LAYER, on); return;
    case EV_SHADOW:       // T-606: the book, its flag, and its ball on the floor gone (or back, once INIT has gone home)
        SetFlag(FLAG_GOT_SHADOW_BOOK, on); SetFlag(FLAG_HIDE_SHADOW_BOOK, on); SetItem(ITEM_SHADOW_BOOK, on);
        return;
    case EV_ORIGIN:       // T-533: the book and its flag; taken, it forgets what it told -- MOM's line and every page
        SetFlag(FLAG_GOT_ORIGIN_BOOK, on);   // come back -- so given again it is told as if just taken off the shelf
        SetItem(ITEM_ORIGIN_BOOK, on);
        if (!on)
            for (i = FLAG_ORIGIN_MOM_SAID; i <= FLAG_ORIGIN_PAGE_9; i++)   // MOM's, then the nine pages, in a run
                FlagClear(i);
        return;
    case EV_HERMETIC:     SetFlag(FLAG_GOT_HERMETIC_LAYER, on); SetItem(ITEM_HERMETIC_LAYER, on); FlagClear(FLAG_HERMETIC_UNMASKED); FlagClear(FLAG_HERMETIC_GLITCHED); return;
    case EV_INSTRUMENT:   SetFlag(FLAG_GOT_INSTRUMENT, on); SetItem(PLAY_ITEM, on); return;   // T-417 P3: and the LYREBIRD / palm
    case EV_GLOBAL_INDEX:
        if (on)
            EnableNationalPokedex();
        else
            DisableNationalPokedex();
        return;
    case EV_STREAM:
        SetItem(ITEM_TEACHY_TV, TRUE); SetItem(ITEM_FAME_CHECKER, TRUE);
        FullyUnlockFameChecker();
        TeachyTvMarkEveryUnlockedShowAsTold();
        return;
    case EV_COMPANION:    SetFlag(FLAG_COMPANION_LINKED, on); return;
    case EV_NOTEBOOK:     SetFlag(FLAG_GOT_NOTEBOOK, on); SetItem(ITEM_NOTEBOOK, on); return;
    case EV_NOTEBOOK_FULL:
        FlagSet(FLAG_GOT_NOTEBOOK); SetItem(ITEM_NOTEBOOK, TRUE);
        Notebook_DebugFillAll();
        return;
    case EV_MARKS_ALL:
        for (i = 0; i < 8; i++)
            SetMark(i, on);
        return;
    case EV_DRIVERS_ALL:
        for (i = 0; i < 8; i++)
            SetItem(ITEM_HM01 + i, on);
        return;
    case EV_ROOTS_ALL:
        for (i = 0; i < 7; i++)
            SetRoot(i, on);
        return;
    case EV_INSIGHTS_AGAIN:
        for (i = 0; i < ARRAY_COUNT(sInsights); i++)
            FlagClear(sInsights[i]);
        FlagClear(FLAG_INSIGHT_LAST);   // T-411: and the last note after them
        return;
    case EV_SONGS_ALL:
        for (i = 0; i < PLAY_SONG_LEARNED_COUNT; i++)
            SetFlag(FLAG_SONG_FIR + i, on);
        for (i = 0; i < PLAY_SONG_LEARNED_COUNT - 1 && !on; i++)
            FlagClear(FLAG_SONG_HEARD_1 + i);   // P4: taken away, a song must be heard again to be learned
        return;
    case EV_NEXUS_LIT:    SetFlag(FLAG_NEXUS_LIT, on); return;
    case EV_YEAR_ALL:
        for (i = 0; i < HOLIDAY_YEAR_LINE_COUNT; i++)
            DaemonsHolidays_DebugSetLine(i, on);
        return;
    case EV_GIFTS_AGAIN:  DaemonsHolidays_DebugGiftsAgain(); return;
    case EV_FOLLOWER:     SetFlag(FLAG_FOLLOWER_OFF, !on); return;
    case EV_FRIEND_0:     SetLeadFriendship(0); return;
    case EV_FRIEND_70:    SetLeadFriendship(70); return;
    case EV_FRIEND_150:   SetLeadFriendship(150); return;
    case EV_FRIEND_255:   SetLeadFriendship(255); return;
    case EV_LEAD_SHINY:   SetLeadShiny(on); return;
    case EV_NEAR_SONG:    Follower_DebugNearSong(); return;    // T-596
    case EV_ASK_SING:     Follower_DebugAskToSing(); return;
    case EV_FEEL_3H:      Feelings_DebugAge(FEELINGS_HALF_LIFE); return;          // T-431
    case EV_FEEL_12H:     Feelings_DebugAge(FEELINGS_HALF_LIFE * 4); return;
    case EV_FEEL_DAY:     Feelings_DebugAge(FEELINGS_LOOK_BACK + 1); return;
    case EV_FEEL_GLAD:    Feelings_DebugPushLead(MIND_GLAD); return;               // T-849: by ONE MIND's axis
    case EV_FEEL_MAD:     Feelings_DebugPushLead(MIND_MAD); return;
    case EV_FEEL_SAD:     Feelings_DebugPushLead(MIND_SAD); return;
    case EV_FEEL_AFRAID:  Feelings_DebugPushLead(MIND_AFRAID); return;
    case EV_FEEL_COMPANIONSHIP: Feelings_DebugPushLead(MIND_COMPANIONSHIP); return;
    case EV_FEEL_BELONGING:     Feelings_DebugPushLead(MIND_BELONGING); return;
    case EV_FEEL_ENGAGEMENT:    Feelings_DebugPushLead(MIND_ENGAGEMENT); return;
    case EV_FEEL_EXCITEMENT:    Feelings_DebugPushLead(MIND_EXCITEMENT); return;
    case EV_FEEL_USE_ITEM: Feelings_DebugUseItem(); return;                     // T-433
    case EV_CRYSTAL_AGAIN: FlagClear(FLAG_HEARD_CRYSTAL_AT_RECEIVER); return;   // T-457: her line, heard again at the receiver
    case EV_THREE_CLOSURE:    Three_DebugCycle(THREE_CLOSURE); return;          // T-454
    case EV_THREE_ATTUNEMENT: Three_DebugCycle(THREE_ATTUNEMENT); return;
    case EV_THREE_VOLTAGE:    Three_DebugCycle(THREE_VOLTAGE); return;
    case EV_THREE_AUTO:       Three_DebugAllAuto(); return;
    case EV_SPIRIT_UP:        Spirits_DebugStepLead(TRUE); return;               // T-519
    case EV_SPIRIT_DOWN:      Spirits_DebugStepLead(FALSE); return;
    case EV_SPIRIT_GOOD:      Spirits_DebugSetLead(SPIRITS_GOOD); return;
    case EV_SPIRIT_MIDDLE:    Spirits_DebugSetLead(SPIRITS_AS_IT_IS); return;
    case EV_SPIRIT_LOW:       Spirits_DebugSetLead(SPIRITS_LOW); return;
    case EV_SPIRIT_SURE:      if (on != Spirits_DebugSure()) Spirits_DebugToggleSure(); return;
    case EV_ITS_DREAM:    DaemonsItsDream_DebugReceive(); return;               // T-462: what a SYNC would write
    case EV_TRADE_IN:     DbgTradeArrives(SPECIES_HAUNTER, FALSE, SPECIES_NONE, FALSE); return;   // T-473: what a SYNC would write
    case EV_LOAN_IN:      DbgTradeArrives(SPECIES_KADABRA, TRUE, SPECIES_NONE, FALSE); return;
    case EV_GIFT_IN:      DbgTradeArrives(SPECIES_MACHOKE, FALSE, SPECIES_NONE, TRUE); return;    // T-492: a gift
    case EV_PAIR_PENGUIN: DbgTradeArrives(SPECIES_SPHEAL, FALSE, SPECIES_WAILMER, FALSE); return;  // T-474: PENGUIN for DOLPHIN
    case EV_PAIR_DOLPHIN: DbgTradeArrives(SPECIES_WAILMER, FALSE, SPECIES_SPHEAL, FALSE); return;  // DOLPHIN for PENGUIN
    case EV_PAIR_OTHER:   DbgTradeArrives(SPECIES_SPHEAL, FALSE, SPECIES_HAUNTER, FALSE); return;  // for anything else: none
    case EV_PAIR_LOAN:    DbgTradeArrives(SPECIES_SPHEAL, TRUE, SPECIES_WAILMER, FALSE); return;   // LOAN wins
    case EV_SOUNDING:                                                           // T-458: what a SYNC would write
    {
        struct BoxPokemon *away = DaemonFirstAway();

        if (away != NULL)
            away->signal = (away->signal + 1) & 3;
        return;
    }
    }
    if (ev >= EV_YEAR1 && ev <= EV_YEAR12)
    {
        DaemonsHolidays_DebugSetLine(ev - EV_YEAR1, on);
        return;
    }
    if (ev >= EV_SONG1 && ev <= EV_SONG8)
    {
        SetFlag(FLAG_SONG_FIR + (ev - EV_SONG1), on);
        if (!on && ev > EV_SONG1)
            FlagClear(FLAG_SONG_HEARD_1 + (ev - EV_SONG1 - 1));   // P4: heard again before it is learned again
    }
    if (ev >= EV_MARK1 && ev <= EV_MARK8)
        SetMark(ev - EV_MARK1, on);
    else if (ev >= EV_DRIVER1 && ev <= EV_DRIVER8)
        SetItem(ITEM_HM01 + (ev - EV_DRIVER1), on);
    else if (ev >= EV_ROOT1 && ev <= EV_ROOT7)
        SetRoot(ev - EV_ROOT1, on);
}

//  T-473 (C-219): a daemon arriving from another player, as the companion's SYNC writes it -- its own trainer (made here:
//  TRADER, an id that is not the player's), TRADED_IN, LOAN for a loan, the C-184 marker -- into the party, or the PC
//  when the party is full; then the load-time finish runs at once, as Continue would run it.
static const u8 sText_DbgTrader[] = _("TRADER");

static void DbgTradeArrives(u16 species, bool8 loan, u16 partner, bool8 gifted)
{
    struct Pokemon mon;
    struct BoxPokemon *box = NULL;
    u8 ribbons = 1 << 2;
    u32 otId = 0x5EED1234;
    s32 i, j;

    CreateMon(&mon, species, 30, USE_RANDOM_IVS, FALSE, 0, OT_ID_PRESET, otId);
    SetMonData(&mon, MON_DATA_OT_NAME, sText_DbgTrader);
    SetMonData(&mon, MON_DATA_UNUSED_RIBBONS, &ribbons);
    mon.box.daemonsTradedIn = 1;
    mon.box.daemonsLoan = loan;
    mon.box.daemonsTradePartner = partner;   // T-474: what the companion writes beside TRADED_IN
    mon.box.daemonsGifted = gifted;          // T-492: C-223's gift -- with TRADED_IN, partner 0
    if (gPlayerPartyCount < PARTY_SIZE)
    {
        CopyMon(&gPlayerParty[gPlayerPartyCount], &mon, sizeof(mon));
        gPlayerPartyCount++;
    }
    else
    {
        for (i = 0; i < TOTAL_BOXES_COUNT && box == NULL; i++)
            for (j = 0; j < IN_BOX_COUNT && box == NULL; j++)
                if (GetBoxMonData(GetBoxedMonPtr(i, j), MON_DATA_SPECIES, NULL) == SPECIES_NONE)
                    box = GetBoxedMonPtr(i, j);
        if (box == NULL)
            return;
        CopyMon(box, &mon.box, sizeof(mon.box));
    }
    DaemonsCarried_OnLoad();
}

//  ---------------------------------------------------------------- the list

static void Task_DbgEventsList(u8 taskId);

#define tListId   data[0]
#define tWindowId data[1]
#define tCount    data[2]
#define tShown    data[3]
#define tArrows   data[4]
#define tWidth    data[5]
#define tArmed    data[6]

static void MoveCursor_DbgEvents(s32 itemIndex, bool8 onInit, struct ListMenu *list)
{
    if (!onInit)
        PlaySE(SE_SELECT);
    sArrowScroll = list->cursorPos;   // T-421: the scroll (cursorPos is the top item), not the cursor's row
}

//  T-431: "1 G 12 M 0 S 30 C-15 F 70" -- a party slot's feelings now, and its friendship; "·" before one never pushed
//  (an old save's, a trade's), EGG and - for an egg and an empty slot, AWAY after one the companion carries.
static u8 *FeelNumber(u8 *dst, u8 letter, s16 value)
{
    *dst++ = letter;
    if (value < 0)
    {
        *dst++ = CHAR_HYPHEN;
        value = -value;
    }
    dst = ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_LEFT_ALIGN, 3);
    *dst++ = CHAR_SPACE;
    *dst = EOS;
    return dst;
}

static void FeelingsLabel(u8 *label, u8 slot)
{
    static const u8 sEgg[] = _("EGG");
    static const u8 sAway[] = _("AWAY");
    struct Pokemon *mon = &gPlayerParty[slot];
    struct DaemonFeelings f;
    u8 *p = label;

    *p++ = CHAR_1 + slot;
    *p++ = CHAR_SPACE;
    *p = EOS;
    if (!GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES))
    {
        *p++ = CHAR_HYPHEN;
        *p = EOS;
        return;
    }
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        StringCopy(p, sEgg);
        return;
    }
    if (!Feelings_IsSet(&mon->box))
    {
        bool8 fromClock;

        p = StringCopy(p, sMark_Not);
        Feelings_Now(&fromClock);   // T-431 P2: the clock read even so, for the theatre's `feel` (gFeelingsDebugNow)
    }
    Feelings_Get(&mon->box, &f);
    p = FeelNumber(p, CHAR_G, f.glad);
    p = FeelNumber(p, CHAR_M, f.mad);
    p = FeelNumber(p, CHAR_S, f.sad);
    p = FeelNumber(p, CHAR_C, f.calm);
    p = FeelNumber(p, CHAR_F, GetMonData(mon, MON_DATA_FRIENDSHIP));
    if (DaemonIsAway(mon))
        StringCopy(p, sAway);
}

static void BuildLabels(void)
{
    const struct DbgRow *rows = sPages[sPage].rows;
    u8 n = sPages[sPage].count, i;

    sItems = AllocZeroed(n * sizeof(struct ListMenuItem));
    sLabels = AllocZeroed(n * DBG_LABEL);
    for (i = 0; i < n; i++)
    {
        u8 *label = sLabels + i * DBG_LABEL;
        const u8 *mark = rows[i].kind == R_TOGGLE ? (IsHeld(rows[i].arg) ? sMark_Held : sMark_Not) : sMark_Give;

        if (rows[i].kind == R_VIEW && rows[i].arg >= EV_SPIRIT_SLOT1 && rows[i].arg <= EV_SPIRIT_SLOT6)   // T-519
            Spirits_DebugLabel(label, rows[i].arg - EV_SPIRIT_SLOT1);
        else if (rows[i].kind == R_VIEW)
            FeelingsLabel(label, rows[i].arg - EV_FEEL_SLOT1);
        else if (rows[i].kind == R_PICK)                                  // T-454
            Three_DebugLabel(label, rows[i].arg - EV_THREE_SLOT1);
        else if (sPage == PG_THREE && rows[i].arg == EV_SUBTLE)            // T-454: the gate, open or not
            StringCopy(label, IsHeld(EV_SUBTLE) ? sName_ThreeBookHeld : sName_ThreeNotYet);
        else if (rows[i].arg == EV_SOUNDING && rows[i].kind == R_GIVE)     // T-458: the level it holds now
        {
            struct BoxPokemon *away = DaemonFirstAway();

            if (away == NULL)
                StringCopy(StringCopy(label, mark), sName_SoundingNone);
            else
                ConvertIntToDecimalStringN(StringCopy(StringCopy(label, mark), rows[i].name), DaemonBoxGetSignal(away), STR_CONV_MODE_LEFT_ALIGN, 1);
        }
        else if (rows[i].arg == EV_LIGHT_NIGHTS)                          // T-528: which nights the light shows
        {
            static const u8 *const which[] = { sName_LightByDate, sName_LightEvery, sName_LightNone };

            StringCopy(StringCopy(StringCopy(label, mark), rows[i].name), which[gAuroraDebugNights % 3]);
        }
        else if (rows[i].arg == EV_ITS_DREAM && rows[i].kind == R_GIVE)    // T-462: the image and night it will fake
        {
            static const u8 *const nights[] = { sName_ItsBroken, sName_ItsQuiet, sName_ItsVivid };
            u8 image, quality;
            u8 *end;

            DaemonsItsDream_DebugNext(&image, &quality);
            end = ConvertIntToDecimalStringN(StringCopy(StringCopy(label, mark), rows[i].name), image, STR_CONV_MODE_LEFT_ALIGN, 2);
            StringCopy(end, nights[quality - 1]);
        }
        else
            StringCopy(StringCopy(label, mark), rows[i].name);
        sItems[i].label = label;
        sItems[i].index = i;
    }
}

void DaemonsDebug_EventsStart(void)
{
    sPage = PG_EVENTS;
    StringCopy(gStringVar4, sTitles[sPage]);
}

//  VAR_RESULT: the row chosen on page sPage, DBG_BACK (B on a page under GAME EVENTS) or DBG_CLOSE (B on it).
void DaemonsDebug_EventsChoose(void)
{
    struct ListMenuTemplate template = {0};
    struct WindowTemplate win;
    u8 taskId = CreateTask(Task_DbgEventsList, 80);
    struct Task *task = &gTasks[taskId];
    s32 i, width, widest = 0;

    BuildLabels();
    task->tCount = sPages[sPage].count;
    for (i = 0; i < task->tCount; i++)
    {
        width = GetStringWidth(FONT_NORMAL, sItems[i].label, 1);
        if (width > widest)
            widest = width;
    }
    task->tShown = task->tCount < DBG_MAX_SHOWN ? task->tCount : DBG_MAX_SHOWN;
    task->tWidth = (widest + 9) / 8 + 1;
    win = SetWindowTemplateFields(0, 1, 1, task->tWidth, task->tShown * 2, 15, 0x038);
    task->tWindowId = AddWindow(&win);
    SetStdWindowBorderStyle(task->tWindowId, 0);

    template.items = sItems;
    template.moveCursorFunc = MoveCursor_DbgEvents;
    template.totalItems = task->tCount;
    template.maxShowed = task->tShown;
    template.windowId = task->tWindowId;
    template.item_X = 8;
    template.cursorPal = 2;
    template.fillValue = 1;
    template.cursorShadowPal = 3;
    template.lettersSpacing = 1;
    template.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    template.fontId = FONT_NORMAL;

    if (sRow[sPage] + sScroll[sPage] >= task->tCount)
        sRow[sPage] = sScroll[sPage] = 0;
    sArrowScroll = sScroll[sPage];
    if (task->tCount > task->tShown)
    {
        struct ScrollArrowsTemplate arrows = {
            .firstArrowType = SCROLL_ARROW_UP, .secondArrowType = SCROLL_ARROW_DOWN, .tileTag = 2000, .palTag = 100,
        };
        arrows.firstX = arrows.secondX = 4 * task->tWidth + 8;
        arrows.firstY = 8;
        arrows.secondY = 16 * task->tShown + 10;
        arrows.fullyDownThreshold = task->tCount - task->tShown;
        task->tArrows = AddScrollIndicatorArrowPair(&arrows, &sArrowScroll);
    }
    task->tListId = ListMenuInit(&template, sScroll[sPage], sRow[sPage]);
    PutWindowTilemap(task->tWindowId);
    CopyWindowToVram(task->tWindowId, COPYWIN_FULL);
}

static void DestroyDbgEventsList(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    ListMenuGetScrollAndRow(task->tListId, &sScroll[sPage], &sRow[sPage]);
    if (task->tCount > task->tShown)
        RemoveScrollIndicatorArrowPair(task->tArrows);
    DestroyListMenuTask(task->tListId, NULL, NULL);
    Free(sItems);
    Free(sLabels);
    sItems = NULL;
    sLabels = NULL;
    ClearStdWindowAndFrameToTransparent(task->tWindowId, TRUE);
    FillWindowPixelBuffer(task->tWindowId, PIXEL_FILL(0));
    ClearWindowTilemap(task->tWindowId);
    CopyWindowToVram(task->tWindowId, COPYWIN_GFX);
    RemoveWindow(task->tWindowId);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void Task_DbgEventsList(u8 taskId)
{
    s32 input;

    if (!gTasks[taskId].tArmed)
    {
        if (JOY_HELD(A_BUTTON | B_BUTTON))
            return;
        gTasks[taskId].tArmed = TRUE;
    }
    input = ListMenu_ProcessInput(gTasks[taskId].tListId);
    if (input == LIST_NOTHING_CHOSEN)
        return;
    gSpecialVar_Result = input == LIST_CANCEL ? (sPage == PG_EVENTS ? DBG_CLOSE : DBG_BACK) : input;
    PlaySE(SE_SELECT);
    DestroyDbgEventsList(taskId);
}

//  VAR_RESULT is the row (or DBG_BACK). It is done -- a page opened, an event given or taken -- and gStringVar4 says
//  what happened, for the script to show above the next list.
void DaemonsDebug_EventsDo(void)
{
    const struct DbgRow *row;
    bool8 on;

    if (gSpecialVar_Result == DBG_BACK)
    {
        sPage = PG_EVENTS;
        StringCopy(gStringVar4, sTitles[sPage]);
        return;
    }
    row = &sPages[sPage].rows[gSpecialVar_Result];
    if (row->kind == R_VIEW)
    {
        StringCopy(gStringVar4, sTitles[sPage]);
        return;
    }
    if (row->kind == R_PICK)   // T-454
    {
        Three_DebugPick(row->arg - EV_THREE_SLOT1);
        StringCopy(gStringVar4, sTitles[sPage]);
        return;
    }
    if (row->kind == R_PAGE)
    {
        sPage = row->arg;
        StringCopy(gStringVar4, sTitles[sPage]);
        return;
    }
    on = row->kind == R_TOGGLE ? !IsHeld(row->arg) : TRUE;
    Apply(row->arg, on);
    StringCopy(gStringVar1, row->name);
    StringExpandPlaceholders(gStringVar4, on ? sText_Given : sText_Taken);
}

//  After DaemonsDebug_EventsChoose: VAR_0x8004 is TRUE when the row chosen asks first, and gStringVar4 the question;
//  3 (T-608) when it is USE THE ITEM ON SLOT 1 with an item that evolves the daemon there.
void DaemonsDebug_EventsAsk(void)
{
    gSpecialVar_0x8004 = FALSE;
    if (gSpecialVar_Result == DBG_BACK || gSpecialVar_Result == DBG_CLOSE)
        return;
    if (sPages[sPage].rows[gSpecialVar_Result].kind == R_SCREEN)   // T-452: 2, and the script opens ART C
    {
        gSpecialVar_0x8004 = 2;
        StringCopy(gStringVar4, sTitles[sPage]);
        return;
    }
    if (sPages[sPage].rows[gSpecialVar_Result].arg == EV_FEEL_USE_ITEM
     && GetEvolutionTargetSpecies(&gPlayerParty[0], EVO_MODE_ITEM_USE, gSpecialVar_ItemId) != SPECIES_NONE)
    {
        gSpecialVar_0x8004 = 3;   // T-608: an evolution item -- GAME EVENTS closes, and the scene ends on the field
        return;
    }
    if (sPages[sPage].rows[gSpecialVar_Result].arg == EV_PROFILE && sPages[sPage].rows[gSpecialVar_Result].kind == R_GIVE)
    {
        gSpecialVar_0x8004 = 4;   // T-816: it warps, so GAME EVENTS closes
        return;
    }
    if (sPages[sPage].rows[gSpecialVar_Result].kind != R_ASK)
        return;
    gSpecialVar_0x8004 = TRUE;
    StringCopy(gStringVar1, sPages[sPage].rows[gSpecialVar_Result].name);
    StringExpandPlaceholders(gStringVar4, sText_Ask);
}

//  NO to the question: nothing is done, and the list comes back saying so.
void DaemonsDebug_EventsNotDone(void)
{
    StringExpandPlaceholders(gStringVar4, sText_NotGiven);
}

#undef tListId
#undef tWindowId
#undef tCount
#undef tShown
#undef tArrows
#undef tWidth
#undef tArmed

#include "data/daemons_debug_artc.h"   // T-452: ART C, the arm-C trial's old / new viewer

#else

//  The release ROMs have no DEBUG menu; the specials table still names these.
void DaemonsDebug_EventsStart(void) {}
void DaemonsDebug_EventsChoose(void) {}
void DaemonsDebug_EventsDo(void) {}
void DaemonsDebug_EventsAsk(void) {}
void DaemonsDebug_EventsNotDone(void) {}

#endif
