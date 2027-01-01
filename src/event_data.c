#include "global.h"
#include "event_data.h"
#include "item_menu.h"
#include "quest_log.h"
#include "daemons_holidays.h"

static bool8 IsFlagOrVarStoredInQuestLog(u16 idx, u8 a1);

#define NUM_SPECIAL_FLAGS  (SPECIAL_FLAGS_END - SPECIAL_FLAGS_START + 1)
#define NUM_TEMP_FLAGS     (TEMP_FLAGS_END - TEMP_FLAGS_START + 1)
#define NUM_TEMP_VARS      (TEMP_VARS_END - TEMP_VARS_START + 1)

#define SPECIAL_FLAGS_SIZE (NUM_SPECIAL_FLAGS / 8)  // 8 flags per byte
#define TEMP_FLAGS_SIZE    (NUM_TEMP_FLAGS / 8)
#define TEMP_VARS_SIZE     (NUM_TEMP_VARS * 2)      // 1/2 var per byte

EWRAM_DATA u16 gSpecialVar_0x8000 = 0;
EWRAM_DATA u16 gSpecialVar_0x8001 = 0;
EWRAM_DATA u16 gSpecialVar_0x8002 = 0;
EWRAM_DATA u16 gSpecialVar_0x8003 = 0;
EWRAM_DATA u16 gSpecialVar_0x8004 = 0;
EWRAM_DATA u16 gSpecialVar_0x8005 = 0;
EWRAM_DATA u16 gSpecialVar_0x8006 = 0;
EWRAM_DATA u16 gSpecialVar_0x8007 = 0;
EWRAM_DATA u16 gSpecialVar_0x8008 = 0;
EWRAM_DATA u16 gSpecialVar_0x8009 = 0;
EWRAM_DATA u16 gSpecialVar_0x800A = 0;
EWRAM_DATA u16 gSpecialVar_0x800B = 0;
EWRAM_DATA u16 gSpecialVar_Result = 0;
EWRAM_DATA u16 gSpecialVar_LastTalked = 0;
EWRAM_DATA u16 gSpecialVar_Facing = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxId = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxPos = 0;
EWRAM_DATA u16 gSpecialVar_TextColor = 0;
EWRAM_DATA u16 gSpecialVar_PrevTextColor = 0;
EWRAM_DATA u16 gSpecialVar_0x8014 = 0;
EWRAM_DATA u8 sSpecialFlags[SPECIAL_FLAGS_SIZE] = {};

COMMON_DATA u16 gLastQuestLogStoredFlagOrVarIdx = 0;

extern u16 *const gSpecialVars[];

void InitEventData(void)
{
    memset(gSaveBlock1Ptr->flags, 0, sizeof(gSaveBlock1Ptr->flags));
    memset(gSaveBlock1Ptr->vars, 0, sizeof(gSaveBlock1Ptr->vars));
    memset(sSpecialFlags, 0, sizeof(sSpecialFlags));
    //  An old save reads these as zero anyway -- nothing has ever written to
    //  that filler -- but a new game should not depend on that being true.
    memset(gSaveBlock2Ptr->daemonsFlags, 0, sizeof(gSaveBlock2Ptr->daemonsFlags));
}

void ClearTempFieldEventData(void)
{
    memset(gSaveBlock1Ptr->flags + (TEMP_FLAGS_START / 8), 0, TEMP_FLAGS_SIZE);
    memset(gSaveBlock1Ptr->vars + ((TEMP_VARS_START - VARS_START) * 2), 0, TEMP_VARS_SIZE);
    FlagClear(FLAG_SYS_WHITE_FLUTE_ACTIVE);
    FlagClear(FLAG_SYS_BLACK_FLUTE_ACTIVE);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_SPECIAL_WILD_BATTLE);
    FlagClear(FLAG_SYS_INFORMED_OF_LOCAL_WIRELESS_PLAYER);
}

// Unused
static void DisableNationalPokedex_RSE(void)
{
    u16 *ptr = GetVarPointer(VAR_0x403C);
    gSaveBlock2Ptr->pokedex.unused = 0;
    *ptr = 0;
    FlagClear(FLAG_0x838);
}

// The magic numbers used here (0xDA and 0x0302) correspond to those
// used in RSE for enabling the national Pokedex
void EnableNationalPokedex_RSE(void)
{
    // Note: the var, struct member, and flag are never used
    u16 *ptr = GetVarPointer(VAR_0x403C);
    gSaveBlock2Ptr->pokedex.unused = 0xDA;
    *ptr = 0x0302;
    FlagSet(FLAG_0x838);
}

// Unused
static bool32 IsNationalPokedexEnabled_RSE(void)
{
    if (gSaveBlock2Ptr->pokedex.unused == 0xDA
            && VarGet(VAR_0x403C) == 0x0302
            && FlagGet(FLAG_0x838))
        return TRUE;

    return FALSE;
}

void DisableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0;
    *nationalDexVar = 0;
    FlagClear(FLAG_SYS_NATIONAL_DEX);
}

void EnableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0xB9;
    *nationalDexVar = 0x6258;
    FlagSet(FLAG_SYS_NATIONAL_DEX);
    //  T-334: the three beasts may stand now (DaemonsGlobalIndexLegendFlags kept them hidden until this)
    FlagClear(FLAG_HIDE_GLOBAL_ENTEI);
    FlagClear(FLAG_HIDE_GLOBAL_RAIKOU);
    FlagClear(FLAG_HIDE_GLOBAL_SUICUNE);
}

//  T-334: the GLOBAL INDEX's fixed encounters that may not stand yet (tools/gbaglobalindex.py places them). Run on
//  every map load, before the map's objects are read: the three beasts stay hidden until the GLOBAL INDEX is held,
//  and each edition's own legend stands only in its edition. It only ever SETS a flag -- one that is gone stays gone,
//  and EnableNationalPokedex is what lets the beasts stand.
void DaemonsGlobalIndexLegendFlags(void)
{
    if (!IsNationalPokedexEnabled())
    {
        FlagSet(FLAG_HIDE_GLOBAL_ENTEI);
        FlagSet(FLAG_HIDE_GLOBAL_RAIKOU);
        FlagSet(FLAG_HIDE_GLOBAL_SUICUNE);
    }
#ifdef FIRERED
    FlagSet(FLAG_HIDE_GLOBAL_KYOGRE);
#else
    FlagSet(FLAG_HIDE_GLOBAL_REGIROCK);
    FlagSet(FLAG_HIDE_GLOBAL_GROUDON);
#endif
}

//  T-457 (bible 4.37, the second joining): once CRYSTAL is home from THE ANNEX and the GLOBAL INDEX is held, the two
//  halves have met -- her receiver stands on her desk, the papers are on her shelf, BRAZEN's board loses its scores
//  and the CHECKPOINT keepers listen. In play the GLOBAL INDEX always comes first (CELIO's RUBY waits on it) and the
//  flag is set on the walk home from THE ANNEX; a debug save may hold the two in either order. Run on every map
//  load, before the map's objects are read, like DaemonsGlobalIndexLegendFlags. Once set it stays set.
void DaemonsSecondJoining(void)
{
    if (!FlagGet(FLAG_SECOND_JOINING) && FlagGet(FLAG_CRYSTAL_READ_PAYLOAD) && IsNationalPokedexEnabled())
        FlagSet(FLAG_SECOND_JOINING);
    if (FlagGet(FLAG_SECOND_JOINING))
        FlagClear(FLAG_HIDE_CRYSTAL_RECEIVER);
    else
        FlagSet(FLAG_HIDE_CRYSTAL_RECEIVER);
    //  T-460: one day a year, after the joining, there are flowers on her desk. Nobody says why, or names the day.
    if (FlagGet(FLAG_SECOND_JOINING) && DaemonsIsCalendarDay(10, 3))
        FlagClear(FLAG_HIDE_CRYSTAL_FLOWERS);
    else
        FlagSet(FLAG_HIDE_CRYSTAL_FLOWERS);
}

bool32 IsNationalPokedexEnabled(void)
{
    if (gSaveBlock2Ptr->pokedex.nationalMagic == 0xB9
            && VarGet(VAR_NATIONAL_DEX) == 0x6258
            && FlagGet(FLAG_SYS_NATIONAL_DEX))
        return TRUE;

    return FALSE;
}

void DisableMysteryGift(void)
{
    FlagClear(FLAG_SYS_MYSTERY_GIFT_ENABLED);
}

void EnableMysteryGift(void)
{
    FlagSet(FLAG_SYS_MYSTERY_GIFT_ENABLED);
}

bool32 IsMysteryGiftEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_GIFT_ENABLED);
}

void ClearMysteryGiftFlags(void)
{
    FlagClear(FLAG_MYSTERY_GIFT_DONE);
    FlagClear(FLAG_MYSTERY_GIFT_1);
    FlagClear(FLAG_MYSTERY_GIFT_2);
    FlagClear(FLAG_MYSTERY_GIFT_3);
    FlagClear(FLAG_MYSTERY_GIFT_4);
    FlagClear(FLAG_MYSTERY_GIFT_5);
    FlagClear(FLAG_MYSTERY_GIFT_6);
    FlagClear(FLAG_MYSTERY_GIFT_7);
    FlagClear(FLAG_MYSTERY_GIFT_8);
    FlagClear(FLAG_MYSTERY_GIFT_9);
    FlagClear(FLAG_MYSTERY_GIFT_10);
    FlagClear(FLAG_MYSTERY_GIFT_11);
    FlagClear(FLAG_MYSTERY_GIFT_12);
    FlagClear(FLAG_MYSTERY_GIFT_13);
    FlagClear(FLAG_MYSTERY_GIFT_14);
    FlagClear(FLAG_MYSTERY_GIFT_15);
}

void ClearMysteryGiftVars(void)
{
    VarSet(VAR_EVENT_PICHU_SLOT, 0);
    VarSet(VAR_MYSTERY_GIFT_1,  0);
    VarSet(VAR_MYSTERY_GIFT_2,  0);
    VarSet(VAR_MYSTERY_GIFT_3,  0);
    VarSet(VAR_MYSTERY_GIFT_4,  0);
    VarSet(VAR_MYSTERY_GIFT_5,  0);
    VarSet(VAR_MYSTERY_GIFT_6,  0);
    VarSet(VAR_MYSTERY_GIFT_7,  0);
    VarSet(VAR_ALTERING_CAVE_WILD_SET, 0);
}

void DisableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0);
    FlagClear(FLAG_SYS_RESET_RTC_ENABLE);
}

void EnableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0x0920);
    FlagSet(FLAG_SYS_RESET_RTC_ENABLE);
}

bool32 CanResetRTC(void)
{
    if (!FlagGet(FLAG_SYS_RESET_RTC_ENABLE))
        return FALSE;
    if (VarGet(VAR_RESET_RTC_ENABLE) != 0x0920)
        return FALSE;
    return TRUE;
}

u16 *GetVarPointer(u16 idx)
{
    u16 *ptr;
    if (idx < VARS_START)
        return NULL;
    if (idx < SPECIAL_VARS_START)
    {
        switch (gQuestLogPlaybackState)
        {
        case QL_PLAYBACK_STATE_STOPPED:
        default:
            break;
        case QL_PLAYBACK_STATE_RUNNING:
            ptr = QuestLogGetFlagOrVarPtr(FALSE, idx);
            if (ptr != NULL)
                gSaveBlock1Ptr->vars[idx - VARS_START] = *ptr;
            break;
        case QL_PLAYBACK_STATE_RECORDING:
            if (IsFlagOrVarStoredInQuestLog(idx - VARS_START, TRUE) == TRUE)
            {
                gLastQuestLogStoredFlagOrVarIdx = idx - VARS_START;
                QuestLogSetFlagOrVar(FALSE, idx, gSaveBlock1Ptr->vars[idx - VARS_START]);
            }
            break;
        }
        return &gSaveBlock1Ptr->vars[idx - VARS_START];
    }
    return gSpecialVars[idx - SPECIAL_VARS_START];
}

static bool8 IsFlagOrVarStoredInQuestLog(u16 idx, bool8 isVar)
{
    if (!isVar)
    {
        if (idx < STORY_FLAGS_START)
            return FALSE;
        if (idx >= SYS_FLAGS && idx < PERMA_SYS_FLAGS_START)
            return FALSE;
    }
    else
    {
        if (idx < VAR_ICE_STEP_COUNT - VARS_START)
            return FALSE;
        if (idx >= VAR_MAP_SCENE_PALLET_TOWN_OAK - VARS_START && idx < VAR_PORTHOLE - VARS_START)
            return FALSE;
    }
    return TRUE;
}

u16 VarGet(u16 idx)
{
    u16 *ptr = GetVarPointer(idx);
    if (ptr == NULL)
        return idx;
    return *ptr;
}

bool8 VarSet(u16 idx, u16 val)
{
    u16 *ptr = GetVarPointer(idx);
    if (ptr == NULL)
        return FALSE;
    *ptr = val;
    return TRUE;
}

u16 VarGetObjectEventGraphicsId(u8 idx)   // T-461: a VAR may name any id
{
    return VarGet(VAR_OBJ_GFX_ID_0 + idx);
}

//  T-17, both halves of it. The first says the new block came OUT of the
//  filler rather than after it; the second says the field below it did not
//  move, which is the whole reason an existing save still loads.
STATIC_ASSERT(sizeof(((struct SaveBlock2 *)0)->filler_B20) + ROUTINE_RECORD_SIZE + 8 + DAEMONS_FLAGS_SIZE == 0x400,
              DaemonsFlagsCameOutOfTheFiller);
STATIC_ASSERT(offsetof(struct SaveBlock2, encryptionKey) == 0xF20,
              DaemonsFlagsMovedNothing);
//  T-427: the house's take sits just below the flags, at the offset the companion reads (companion_export.py).
STATIC_ASSERT(offsetof(struct SaveBlock2, houseTake) == 0xE9C, DaemonsHouseTakeCameOutOfTheFiller);
STATIC_ASSERT(offsetof(struct SaveBlock2, daemonsFlags) == 0xEA0, DaemonsHouseTakeMovedNothing);
//  T-427: the take at CORPUS's fall, just below the take; the companion reads it too (profile_layout's house_take_at_fall).
STATIC_ASSERT(offsetof(struct SaveBlock2, houseTakeAtFall) == 0xE98, DaemonsHouseTakeAtFallCameOutOfTheFiller);
//  T-816: THE PROFILE's record, just below both.
STATIC_ASSERT(offsetof(struct SaveBlock2, routineRecord) == 0xE84, DaemonsRoutineRecordCameOutOfTheFiller);

//  T-406: the INDEX's first-met places came out of the recap's fourth scene, and nothing after them moved.
STATIC_ASSERT(offsetof(struct SaveBlock1, daemonsFirstSeenMagic) == 0x2638, DaemonsFirstSeenIsTheFourthScene);
STATIC_ASSERT(offsetof(struct SaveBlock1, daemonsFirstSeen) == 0x263C, DaemonsFirstSeenAtItsOffset);
STATIC_ASSERT(offsetof(struct SaveBlock1, easyChatProfile) == 0x2CA0, DaemonsFirstSeenMovedNothing);
STATIC_ASSERT(NATIONAL_DEX_COUNT <= DAEMONS_FIRST_SEEN_COUNT, DaemonsFirstSeenHoldsEveryDaemon);
//  T-598: the SUMMONED bits came out of the recap's freed bytes after the dream days, and nothing after them moved.
STATIC_ASSERT(offsetof(struct SaveBlock1, daemonsSummoned) == 0x287C, DaemonsSummonedAfterTheDreamDays);
STATIC_ASSERT(NATIONAL_DEX_COUNT <= DAEMONS_SUMMONED_BYTES * 8, DaemonsSummonedHoldsEveryDaemon);

u8 *GetFlagAddr(u16 idx)
{
    u8 *ptr;
    if (idx == 0)
        return NULL;
    //  Checked BEFORE the vanilla branch, because that one tests only
    //  idx < SPECIAL_FLAGS_START and would index a 288-byte array with 0x900.
    //  Vanilla is safe there only because it never defines a constant above
    //  0x8FF; this range is the first thing that does.
    if (idx >= DAEMONS_FLAGS_START && idx <= DAEMONS_FLAGS_END)
        return &gSaveBlock2Ptr->daemonsFlags[(idx - DAEMONS_FLAGS_START) / 8];
    if (idx < SPECIAL_FLAGS_START)
    {
        switch (gQuestLogPlaybackState)
        {
        case QL_PLAYBACK_STATE_STOPPED:
        default:
            break;
        case QL_PLAYBACK_STATE_RUNNING:
            ptr = QuestLogGetFlagOrVarPtr(TRUE, idx);
            if (ptr != NULL)
                gSaveBlock1Ptr->flags[idx / 8] = *ptr;
            break;
        case QL_PLAYBACK_STATE_RECORDING:
            if (IsFlagOrVarStoredInQuestLog(idx, FALSE) == TRUE)
            {
                gLastQuestLogStoredFlagOrVarIdx = idx;
                QuestLogSetFlagOrVar(TRUE, idx, gSaveBlock1Ptr->flags[idx / 8]);
            }
            break;
        }
        return &gSaveBlock1Ptr->flags[idx / 8];
    }
    return &sSpecialFlags[(idx - SPECIAL_FLAGS_START) / 8];
}

bool8 FlagSet(u16 idx)
{
    u8 *ptr = GetFlagAddr(idx);
    if (ptr != NULL)
        *ptr |= 1 << (idx & 7);
    return FALSE;
}

bool8 FlagClear(u16 idx)
{
    u8 *ptr = GetFlagAddr(idx);
    if (ptr != NULL)
        *ptr &= ~(1 << (idx & 7));
    return FALSE;
}

bool8 FlagGet(u16 idx)
{
    u8 *ptr = GetFlagAddr(idx);
    if (ptr == NULL)
        return FALSE;
    if (!(*ptr & 1 << (idx & 7)))
        return FALSE;
    return TRUE;
}

void ResetSpecialVars(void)
{
    gSpecialVar_0x8000 = 0;
    gSpecialVar_0x8001 = 0;
    gSpecialVar_0x8002 = 0;
    gSpecialVar_0x8003 = 0;
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_0x8006 = 0;
    gSpecialVar_0x8007 = 0;
    gSpecialVar_0x8008 = 0;
    gSpecialVar_0x8009 = 0;
    gSpecialVar_0x800A = 0;
    gSpecialVar_0x800B = 0;
    gSpecialVar_Facing = 0;
    gSpecialVar_Result = 0;
    gSpecialVar_ItemId = 0;
    gSpecialVar_LastTalked = 0;
    gSpecialVar_MonBoxId = 0;
    gSpecialVar_MonBoxPos = 0;
    gSpecialVar_TextColor = 0;
    gSpecialVar_PrevTextColor = 0;
    gSpecialVar_0x8014 = 0;
}
