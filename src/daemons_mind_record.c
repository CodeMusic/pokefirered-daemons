#include "global.h"
#include "item.h"
#include "pokemon.h"
#include "daemons_feelings.h"
#include "daemons_follower.h"
#include "daemons_mind.h"
#include "daemons_mind_record.h"
#include "constants/daemons_mind_kinds.h"
#include "constants/hold_effects.h"
#include "constants/species.h"

// T-849: include/daemons_mind_record.h. The record's bits are daemons_mind.c's (Mind_Pack and Mind_Unpack, the
// companion's pack.ts byte for byte); this is where they live in a BoxPokemon, the game's clock, and the pushes.

#include "data/daemon_natures.h"

struct MindKindRow
{
    s8 tenths[MIND_AXES];
    u16 flags;
};

static const struct MindKindRow sMindKinds[MIND_KIND_COUNT] = { MIND_KIND_ROWS };

// T-471: FEEBAS's BEAUTY, kept as the contest bytes' bit 15 (daemons_feelings.h)
#define BEAUTY_KEPT     0x80
#define BEAUTY_KEPT_AT  170
#define OTHER_CLOCK_AGO 144     // ticks: a daemon stamped by the other clock reads as a day gone, every mood at rest

// The small pushes' carry (the plan's Review Focus 5): the record keeps whole points, so a walk's 0.3 would round to
// nothing. What a store rounds away is kept here, a slot a daemon (by personality and the stamp it was stored with),
// and given back on its next load if nothing else has stamped it since. Lost on a reset: a known, small loss.
#define CARRY_SLOTS 6
struct MindCarry
{
    u32 personality;
    u16 stamp;
    u8 used;
    s8 left[MIND_AXES];     // 128ths of a point
};
static EWRAM_DATA struct MindCarry sCarry[CARRY_SLOTS] = {0};
static EWRAM_DATA u8 sCarryNext = 0;

static s32 Now(s32 *tick, u8 *clock)
{
    bool8 fromClock;
    u16 t = Feelings_Now(&fromClock);

    *tick = t;
    *clock = fromClock ? 1 : 0;
    return (s32)t * MIND_TICK;
}

static const s8 *NatureOf(struct BoxPokemon *boxMon)
{
    static const s8 sNone[MIND_TRAITS] = {0};
    u16 species = GetBoxMonData(boxMon, MON_DATA_SPECIES);

    return species < NUM_SPECIES ? gDaemonNatures[species] : sNone;
}

// friendship 0..255 as the bond, 0..10 points
static s32 BondOf(struct BoxPokemon *boxMon)
{
    return (s32)GetBoxMonData(boxMon, MON_DATA_FRIENDSHIP) * 10 * MIND_FX / 255;
}

static void ReadPacked(struct BoxPokemon *boxMon, struct MindPacked *p)
{
    p->contest[0] = GetBoxMonData(boxMon, MON_DATA_COOL);   // the contest bytes, cool to sheen (pack.ts' order)
    p->contest[1] = GetBoxMonData(boxMon, MON_DATA_BEAUTY);
    p->contest[2] = GetBoxMonData(boxMon, MON_DATA_CUTE);
    p->contest[3] = GetBoxMonData(boxMon, MON_DATA_SMART);
    p->contest[4] = GetBoxMonData(boxMon, MON_DATA_TOUGH);
    p->contest[5] = GetBoxMonData(boxMon, MON_DATA_SHEEN);
    p->filler = GetBoxMonData(boxMon, MON_DATA_DAEMONS_MIND) << 1;
    p->ribbons = GetBoxMonData(boxMon, MON_DATA_COOL_RIBBON)
               | (GetBoxMonData(boxMon, MON_DATA_BEAUTY_RIBBON) << 3)
               | (GetBoxMonData(boxMon, MON_DATA_CUTE_RIBBON) << 6)
               | (GetBoxMonData(boxMon, MON_DATA_SMART_RIBBON) << 9)
               | (GetBoxMonData(boxMon, MON_DATA_TOUGH_RIBBON) << 12);
    p->flags = GetBoxMonData(boxMon, MON_DATA_UNUSED_RIBBONS);
}

// The stamp a record carries: ONE MIND's 11-bit tick, or the old feelings' u16.
static u16 StampOf(const struct MindPacked *p)
{
    if (Mind_IsPacked(p))
        return ((p->contest[4] | (p->contest[5] << 8)) >> 5) & (MIND_STAMP_MOD - 1);
    return p->contest[4] | (p->contest[5] << 8);
}

static struct MindCarry *FindCarry(u32 personality, u16 stamp)
{
    u8 i;

    for (i = 0; i < CARRY_SLOTS; i++)
        if (sCarry[i].used && sCarry[i].personality == personality && sCarry[i].stamp == stamp)
            return &sCarry[i];
    return NULL;
}

void MindRecord_Load(struct BoxPokemon *boxMon, struct Mind *mind, s32 *now)
{
    struct MindPacked p;
    struct MindCarry *carry;
    s32 tick, atLeast = 0;
    u8 clock, i;

    *now = Now(&tick, &clock);
    ReadPacked(boxMon, &p);
    if (Mind_IsPacked(&p) && ((p.flags >> 1) & 1) != clock)
        atLeast = OTHER_CLOCK_AGO;
    Mind_Unpack(&p, NatureOf(boxMon), BondOf(boxMon), tick, *now, clock, atLeast, mind);
    if (Mind_IsPacked(&p) && (carry = FindCarry(GetBoxMonData(boxMon, MON_DATA_PERSONALITY), StampOf(&p))) != NULL)
    {
        for (i = 0; i < MIND_AXES; i++)
        {
            s32 v = mind->v[i] + carry->left[i] * (MIND_FX / 128);

            mind->v[i] = v < -10 * MIND_FX ? -10 * MIND_FX : v > 10 * MIND_FX ? 10 * MIND_FX : v;
        }
    }
}

void MindRecord_Store(struct BoxPokemon *boxMon, const struct Mind *mind, s32 now)
{
    static const u8 sContest[6] = { MON_DATA_COOL, MON_DATA_BEAUTY, MON_DATA_CUTE, MON_DATA_SMART, MON_DATA_TOUGH, MON_DATA_SHEEN };
    struct MindPacked p;
    struct Mind back;
    struct MindCarry *carry;
    s32 tick, left;
    u8 clock, beauty = GetBoxMonData(boxMon, MON_DATA_BEAUTY), keptBeauty, ribbons, rank, i;
    u16 extra;

    Now(&tick, &clock);
    //  T-471: the byte is BEAUTY until the mind first takes it; a BEAUTY that would already evolve is kept.
    keptBeauty = Feelings_IsSet(boxMon) ? (beauty & BEAUTY_KEPT) != 0 : beauty >= BEAUTY_KEPT_AT;
    Mind_Pack(mind, now, tick, keptBeauty, 0, &p);
    for (i = 0; i < 6; i++)
        SetBoxMonData(boxMon, sContest[i], &p.contest[i]);
    extra = p.filler >> 1;
    SetBoxMonData(boxMon, MON_DATA_DAEMONS_MIND, &extra);
    for (i = 0; i < 5; i++)
    {
        rank = (p.ribbons >> (3 * i)) & 7;
        SetBoxMonData(boxMon, MON_DATA_COOL_RIBBON + i, &rank);    // COOL, BEAUTY, CUTE, SMART, TOUGH: 50..54
    }
    ribbons = (GetBoxMonData(boxMon, MON_DATA_UNUSED_RIBBONS) & ~FEELINGS_RIBBON_CLOCK) | FEELINGS_RIBBON_INIT;
    if (clock)
        ribbons |= FEELINGS_RIBBON_CLOCK;
    SetBoxMonData(boxMon, MON_DATA_UNUSED_RIBBONS, &ribbons);

    // what the whole points left behind, for the next load: the mind as it is now, less what the bytes give back
    Mind_Unpack(&p, NatureOf(boxMon), BondOf(boxMon), tick, now, clock, 0, &back);
    carry = NULL;
    for (i = 0; i < CARRY_SLOTS && carry == NULL; i++)
        if (sCarry[i].used && sCarry[i].personality == GetBoxMonData(boxMon, MON_DATA_PERSONALITY))
            carry = &sCarry[i];     // its own slot, kept
    if (carry == NULL)
    {
        carry = &sCarry[sCarryNext];
        sCarryNext = (sCarryNext + 1) % CARRY_SLOTS;
    }
    carry->personality = GetBoxMonData(boxMon, MON_DATA_PERSONALITY);
    carry->stamp = StampOf(&p);
    carry->used = TRUE;
    for (i = 0; i < MIND_AXES; i++)
    {
        left = (Mind_ValueAt(mind, i, now) - back.v[i]) / (MIND_FX / 128);
        carry->left[i] = left < -127 ? -127 : left > 127 ? 127 : left;
    }
}

void MindRecord_Read(struct BoxPokemon *boxMon, struct MindState *out)
{
    struct Mind mind;
    s32 now;

    MindRecord_Load(boxMon, &mind, &now);
    Mind_Read(&mind, now, out);
}

u16 MindRecord_TicksSince(struct BoxPokemon *boxMon)
{
    struct MindPacked p;
    s32 tick;
    u8 clock;

    ReadPacked(boxMon, &p);
    Now(&tick, &clock);
    if (!(p.flags & FEELINGS_RIBBON_INIT) || ((p.flags >> 1) & 1) != clock)
        return 0xFFFF;
    if (Mind_IsPacked(&p))
        return ((tick - StampOf(&p)) % MIND_STAMP_MOD + MIND_STAMP_MOD) % MIND_STAMP_MOD;
    return (u16)(tick - StampOf(&p));
}

static bool8 IsPushable(struct BoxPokemon *boxMon)
{
    return GetBoxMonData(boxMon, MON_DATA_SANITY_HAS_SPECIES)
        && !GetBoxMonData(boxMon, MON_DATA_IS_EGG)
        && !DaemonBoxIsAway(boxMon);
}

void Mind_PushTenths(struct BoxPokemon *boxMon, const s8 *tenths, u16 flags)
{
    struct Mind mind;
    struct MindEvent e;
    s32 now;
    u8 i;

    if (!IsPushable(boxMon))
        return;
    MindRecord_Load(boxMon, &mind, &now);
    e.at = MIND_AT_NOW;
    e.flags = flags | MIND_EV_WHY;      // a game moment's why is its kind: it may start a thought (kept without words)
    e.eases = 0;                        // T-831: only a dream eases a thought, and a dream is the companion's (it comes home in the mind)
    for (i = 0; i < MIND_AXES; i++)
        e.shifts[i] = tenths[i] * 10;
    // T-433: AFFINITY (vanilla's Soothe Bell) makes friendship rise half again as fast; GLAD too.
    if (e.shifts[MIND_GLAD] > 0 && ItemId_GetHoldEffect(GetBoxMonData(boxMon, MON_DATA_HELD_ITEM)) == HOLD_EFFECT_FRIENDSHIP_UP)
        e.shifts[MIND_GLAD] = e.shifts[MIND_GLAD] * 3 / 2;
    Mind_Push(&mind, &e, now);
    MindRecord_Store(boxMon, &mind, now);
}

void Mind_PushKind(struct BoxPokemon *boxMon, u8 kind)
{
    if (kind < MIND_KIND_COUNT)
        Mind_PushTenths(boxMon, sMindKinds[kind].tenths, sMindKinds[kind].flags);
}

#if DAEMONS_DEBUG
void MindRecord_DebugAge(struct BoxPokemon *boxMon, u16 ticks)
{
    struct Mind mind;
    s32 now;

    if (!Feelings_IsSet(boxMon))
        return;
    MindRecord_Load(boxMon, &mind, &now);
    MindRecord_Store(boxMon, &mind, now);           // in ONE MIND's format, stamped now
    {
        struct MindPacked p;
        u32 stamp;

        ReadPacked(boxMon, &p);
        stamp = (StampOf(&p) - ticks) & (MIND_STAMP_MOD - 1);
        // the stamp is contest bits 37-47 (payload 36-46, past FEEBAS's bit 15): bytes 4 and 5 from bit 5
        p.contest[4] = (p.contest[4] & 0x1F) | ((stamp << 5) & 0xE0);
        p.contest[5] = stamp >> 3;
        SetBoxMonData(boxMon, MON_DATA_TOUGH, &p.contest[4]);
        SetBoxMonData(boxMon, MON_DATA_SHEEN, &p.contest[5]);
    }
}
#endif
