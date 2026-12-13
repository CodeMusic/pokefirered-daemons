#include "gba/types.h"
#include "gba/defines.h"
#include "daemons_mind.h"

#ifndef ARRAY_COUNT
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))
#endif

// T-849: ONE MIND's core in C; include/daemons_mind.h says what it is and what it leaves out. Each function names its
// TypeScript twin in daemons-companion server/src/psyche/mind/. Every number is the core's DEFAULT_CONFIG (DRAFT).

#define FX              MIND_FX
#define HOUR            3600
#define DAY             (24 * HOUR)
#define T_RETURN        (4 * HOUR)      // returnHours
#define EVENT_MOST      (3 * FX)        // eventMost
#define MAX_ROUNDS      3               // maxRounds
#define THOUGHT_AT      (6 * FX)        // thoughtAt
#define THOUGHT_END     (2 * FX)        // thoughtEndWithin
#define DRIFT_EVERY     DAY             // driftEvery
#define DRIFT_MOST      4               // driftMost
#define RESTLESS_AFTER  (2 * HOUR)      // restlessAfterH
#define RESTLESS_DRAG   6               // restlessDragAt
#define BLEND_AT        (4 * FX)        // blendAt
#define LONG_AGO        (60 * HOUR)     // further back than RESTLESS or its drag can still change

static const u8 sUnpleasant[MIND_AXES] = { 0, 1, 1, 1, 0, 0, 0, 0 };   // mad, sad, afraid: a shift up is unpleasant

// settle.ts' DRIFT: time at an extreme of an axis moves these traits a point each (here only a trauma uses it).
struct DriftRow
{
    u8 axis;
    s8 sign;
    s8 moves[MIND_TRAITS];  // O, C, E, A, N
};

static const struct DriftRow sDrift[] = {
    { MIND_AFRAID,         1, { 0, 0, -1, 0,  1 } },
    { MIND_AFRAID,        -1, { 0, 0,  1, 0, -1 } },
    { MIND_EXCITEMENT,     1, { 0, 0,  1, 0,  0 } },
    { MIND_EXCITEMENT,    -1, { 0, 0, -1, 0,  0 } },
    { MIND_MAD,            1, { 0, 0,  0, -1, 0 } },
    { MIND_MAD,           -1, { 0, 0,  0, 1,  0 } },
    { MIND_COMPANIONSHIP,  1, { 0, 0,  0, 1,  0 } },
    { MIND_COMPANIONSHIP, -1, { 0, 0,  0, -1, 0 } },
    { MIND_BELONGING,      1, { 0, 0,  0, 1,  0 } },
    { MIND_BELONGING,     -1, { 0, 0,  0, -1, 0 } },
    { MIND_SAD,            1, { 0, 0,  0, 0,  1 } },
    { MIND_SAD,           -1, { 0, 0,  0, 0, -1 } },
    { MIND_GLAD,           1, { 0, 0,  0, 0, -1 } },
    { MIND_GLAD,          -1, { 0, 0,  0, 0,  1 } },
    { MIND_ENGAGEMENT,     1, { 1, 0,  0, 0,  0 } },
    { MIND_ENGAGEMENT,    -1, { -1, 0, 0, 0,  0 } },
};

static s32 Clamp(s32 x, s32 lo, s32 hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static s32 ClampMood(s32 x)
{
    return Clamp(x, -10 * FX, 10 * FX);
}

static s32 Sign(s32 x)
{
    return x > 0 ? 1 : x < 0 ? -1 : 0;
}

static s32 Abs(s32 x)
{
    return x < 0 ? -x : x;
}

static s32 Min(s32 a, s32 b)
{
    return a < b ? a : b;
}

static s32 Max(s32 a, s32 b)
{
    return a > b ? a : b;
}

// nature.ts' roundAway, of n / 3 for a whole n (never a half, so plain rounding of |n| / 3).
static s32 RoundAwayThird(s32 n)
{
    return Sign(n) * ((2 * Abs(n) + 3) / 6);
}

// a / b to the nearest, half away from zero: every step that loses precision rounds, so fixed point drifts no way.
static s32 DivRound(s32 a, s32 b)
{
    return Sign(a) * (s32)((2 * (u32)Abs(a) + (u32)b) / (2 * (u32)b));    // unsigned: 2|a| may pass 2^31
}

// roundAway of a MIND_FX value, to whole points. A tenth is not exact in 4096ths, so a value the TypeScript holds at
// exactly a half can sit a unit under it here: within ROUND_SLACK of a half counts as the half.
#define ROUND_SLACK 1
static s32 RoundAwayFx(s32 x)
{
    return Sign(x) * ((Abs(x) + FX / 2 + ROUND_SLACK) / FX);
}

// ---- nature.ts --------------------------------------------------------------------------------------------------

void Mind_NatureOf(const struct Mind *mind, s8 *nature)
{
    s32 t;

    for (t = 0; t < MIND_TRAITS; t++)
        nature[t] = Clamp(mind->species[t] + mind->drift[t], -10, 10);
}

static void BaseMood(const s8 *n, s32 bond, s32 *base)
{
    s32 b = Clamp(bond, 0, 10 * FX);

    base[MIND_GLAD] = RoundAwayThird(-n[MIND_N]) * FX;
    base[MIND_MAD] = 0;
    base[MIND_SAD] = 0;
    base[MIND_AFRAID] = RoundAwayThird(n[MIND_N]) * FX;
    base[MIND_COMPANIONSHIP] = RoundAwayThird(n[MIND_A]) * FX;
    base[MIND_BELONGING] = ((b + FX) / (2 * FX)) * FX;
    base[MIND_ENGAGEMENT] = RoundAwayThird(n[MIND_O]) * FX;
    base[MIND_EXCITEMENT] = RoundAwayThird(n[MIND_E]) * FX;
}

void Mind_BaseOf(const struct Mind *mind, s32 *base)
{
    s8 n[MIND_TRAITS];

    Mind_NatureOf(mind, n);
    BaseMood(n, mind->bond, base);
}

// bend: each shift clamped to +-eventMost, then bent by the nature (the factors multiply).
static void Bend(const s16 *shifts, const s8 *n, bool8 novel, s32 *out)
{
    s32 axis, d;

    for (axis = 0; axis < MIND_AXES; axis++)
    {
        out[axis] = 0;
        if (shifts[axis] == 0)
            continue;
        d = Clamp(DivRound((s32)shifts[axis] * FX, 100), -EVENT_MOST, EVENT_MOST);
        if (sUnpleasant[axis] ? d > 0 : d < 0)
            d = DivRound(d * (20 + n[MIND_N]), 20);
        if (axis == MIND_COMPANIONSHIP)
            d = DivRound(d * (40 + n[MIND_E]), 40);
        if (axis == MIND_MAD && d > 0)
            d = DivRound(d * (40 - n[MIND_A]), 40);
        if (axis == MIND_ENGAGEMENT && d > 0 && novel)
            d = DivRound(d * (40 + n[MIND_O]), 40);
        out[axis] = d;
    }
}

// ---- curve.ts ---------------------------------------------------------------------------------------------------

static s32 HoldEnd(const struct MindThought *th)
{
    return th->since + th->rounds * T_RETURN;
}

// valueAt: held through its thought, a straight line to base over the return time, then base.
static s32 ValueAt(const struct Mind *mind, s32 axis, const s32 *base, s32 now)
{
    s32 v = mind->v[axis], at = mind->at[axis], from = at, end;

    if (!(now > at))
        return v;
    if (mind->thought.on && mind->thought.axis == axis)
    {
        end = HoldEnd(&mind->thought);
        if (end > at && now < end)
            return v;
        from = Max(at, end);
    }
    if (now < from)
        return v;
    if (now < from + T_RETURN)
        return ClampMood(v + DivRound((base[axis] - v) * (now - from), T_RETURN));
    return base[axis];
}

s32 Mind_ValueAt(const struct Mind *mind, u8 axis, s32 now)
{
    s32 base[MIND_AXES];

    Mind_BaseOf(mind, base);
    return ValueAt(mind, axis, base, now);
}

// ---- push.ts ----------------------------------------------------------------------------------------------------

void Mind_New(struct Mind *mind, const s8 *species, s32 bond, s32 now)
{
    s32 i, base[MIND_AXES];

    for (i = 0; i < MIND_TRAITS; i++)
    {
        mind->species[i] = Clamp(species[i], -10, 10);
        mind->drift[i] = 0;
        mind->drifted[i] = 0;
    }
    mind->driftedSet = 0;
    mind->bond = Clamp(bond, 0, 10 * FX);
    Mind_BaseOf(mind, base);
    for (i = 0; i < MIND_AXES; i++)
    {
        mind->v[i] = base[i];
        mind->at[i] = now;
    }
    mind->thought.on = FALSE;
    mind->thought.axis = 0;
    mind->thought.rounds = 0;
    mind->thought.since = 0;
    mind->together = now;
    mind->seen = now;
}

// settle.ts' canMove: would a step move this trait's nature, within the fence (or nearer the species than it was)?
static bool8 CanMove(const struct Mind *mind, s32 t, s32 s)
{
    s8 n[MIND_TRAITS];
    s32 to;

    Mind_NatureOf(mind, n);
    if (Clamp(n[t] + s, -10, 10) == n[t])
        return FALSE;
    to = Abs(mind->drift[t] + s);
    return to <= DRIFT_MOST || to < Abs(mind->drift[t]);
}

// settle.ts' applyTrauma: the row of the mood it pushed hardest moves at once, within the fence and a point a day.
static void ApplyTrauma(struct Mind *mind, const s32 *shifts, s32 at)
{
    s32 axis, top = -1, t, s;
    const struct DriftRow *row = NULL;
    u32 i;

    for (axis = 0; axis < MIND_AXES; axis++)
        if (shifts[axis] != 0 && (top < 0 || Abs(shifts[axis]) > Abs(shifts[top])))
            top = axis;
    if (top < 0)
        return;
    for (i = 0; i < ARRAY_COUNT(sDrift); i++)
        if (sDrift[i].axis == top && sDrift[i].sign == Sign(shifts[top]))
            row = &sDrift[i];
    if (row == NULL)
        return;
    for (t = 0; t < MIND_TRAITS; t++)
    {
        s = row->moves[t];
        if (!s || ((mind->driftedSet & (1 << t)) && at - mind->drifted[t] < DRIFT_EVERY) || !CanMove(mind, t, s))
            continue;
        mind->drift[t] += s;
        mind->drifted[t] = at;
        mind->driftedSet |= 1 << t;
    }
}

void Mind_Push(struct Mind *mind, const struct MindEvent *e, s32 now)
{
    s32 at, lateLeft, axis, rounds, dev, was, is, a;
    s32 base[MIND_AXES], bent[MIND_AXES], made[MIND_AXES], madeV[MIND_AXES];
    s8 n[MIND_TRAITS];
    s32 causeAxis = -1, causeDev = 0;
    bool8 any = FALSE;

    Mind_Settle(mind, now);
    at = e->at == MIND_AT_NOW ? now : Min(e->at, now);
    Mind_NatureOf(mind, n);
    Mind_BaseOf(mind, base);
    lateLeft = Clamp(T_RETURN - (now - at), 0, T_RETURN);   // left(): what is left of it, out of T_RETURN

    // 1. the shifts, bent and faded, applied to each mood as it is now
    Bend(e->shifts, n, (e->flags & MIND_EV_NOVEL) != 0, bent);
    for (axis = 0; axis < MIND_AXES; axis++)
    {
        made[axis] = DivRound(bent[axis] * lateLeft, T_RETURN);
        if (bent[axis] != 0)
            any = TRUE;
        if (made[axis] != 0)
            madeV[axis] = ClampMood(ValueAt(mind, axis, base, now) + made[axis]);
    }

    // 2. the thought: a mood pushed further out and now thoughtAt or more from base, with a why; of two, the furthest
    rounds = ((n[MIND_N] + 10) * MAX_ROUNDS * 2 + 20) / 40;
    if (!(e->flags & MIND_EV_RESOLVED) && (e->flags & MIND_EV_WHY) && rounds >= 1)
    {
        for (axis = 0; axis < MIND_AXES; axis++)
        {
            if (made[axis] == 0)
                continue;
            dev = madeV[axis] - base[axis];
            if (Abs(dev) >= THOUGHT_AT && Sign(dev) == Sign(made[axis]) && (causeAxis < 0 || Abs(dev) > Abs(causeDev)))
            {
                causeAxis = axis;
                causeDev = dev;
            }
        }
    }
    // comfort that brings what a thought is about to within thoughtEndWithin of base, or past it, ends it
    if (mind->thought.on && made[mind->thought.axis] != 0)
    {
        a = mind->thought.axis;
        was = ValueAt(mind, a, base, now) - base[a];
        is = madeV[a] - base[a];
        if (Abs(is) < THOUGHT_END || Sign(is) != Sign(was))
            mind->thought.on = FALSE;
    }
    if (mind->thought.on && ((e->flags & MIND_EV_RESOLVED) || causeAxis >= 0))
    {
        a = mind->thought.axis;
        mind->v[a] = ValueAt(mind, a, base, now);   // the old thought ends, its axis fading on from here
        mind->at[a] = now;
        mind->thought.on = FALSE;
    }
    // T-831 (the dreams plan, call A): a night that works the thought through takes rounds off it; with none left, or its
    // hold already past, it ends, its axis fading on from where it stood (the TypeScript's mindPush)
    if (mind->thought.on && e->eases > 0)
    {
        s32 left = (s32)mind->thought.rounds - e->eases;
        a = mind->thought.axis;
        if (left >= 1 && mind->thought.since + left * T_RETURN > now)
            mind->thought.rounds = left;
        else
        {
            mind->v[a] = ValueAt(mind, a, base, now);
            mind->at[a] = now;
            mind->thought.on = FALSE;
        }
    }
    for (axis = 0; axis < MIND_AXES; axis++)
    {
        if (made[axis] != 0)
        {
            mind->v[axis] = madeV[axis];
            mind->at[axis] = now;
        }
    }
    if (causeAxis >= 0)
    {
        mind->thought.on = TRUE;
        mind->thought.axis = causeAxis;
        mind->thought.rounds = rounds;
        mind->thought.since = now;
    }

    // 3. the causes: not kept here (the compact profile has none)

    // 4. together, and a trauma (never from talk)
    if (e->flags & MIND_EV_TOGETHER)
        mind->together = Max(mind->together, at);
    if ((e->flags & MIND_EV_TRAUMA) && !(e->flags & MIND_EV_TALK) && any)
        ApplyTrauma(mind, bent, at);
}

// ---- settle.ts (without the extreme record, its drift and healing: the companion's) ---------------------------

void Mind_Settle(struct Mind *mind, s32 now)
{
    struct Mind m0 = *mind;
    s32 base0[MIND_AXES], axis, t, end;
    bool8 back = now < m0.seen;     // the clock went back: what was seen is still what happened

    Mind_BaseOf(&m0, base0);
    for (t = 0; t < MIND_TRAITS; t++)
    {
        if ((mind->driftedSet & (1 << t)) && mind->drifted[t] > now)
            mind->drifted[t] = now;
        // heal()'s first line: a trait with drift and no stamp (an unpacked one) has its clock start now, so a trauma
        // just after a load still waits its day (healing itself, a point back every 14 days, is the companion's)
        if (mind->drift[t] != 0 && !(mind->driftedSet & (1 << t)))
        {
            mind->drifted[t] = now;
            mind->driftedSet |= 1 << t;
        }
    }

    // 3. a thought that has run its course is let go, the mood fading on from where it stood
    if (m0.thought.on)
    {
        end = HoldEnd(&m0.thought);
        if (back)
            mind->thought.since = m0.thought.since > m0.seen ? now : m0.thought.since + (now - m0.seen);
        else if (m0.thought.since > now)
            mind->thought.since = now;
        else if (now >= end)
        {
            mind->at[m0.thought.axis] = Max(m0.at[m0.thought.axis], Min(end, now));
            mind->thought.on = FALSE;
        }
    }

    // 4. nothing is stamped later than now; after a clock that went back, each mood stands where it had faded to
    for (axis = 0; axis < MIND_AXES; axis++)
    {
        if (back)
        {
            mind->v[axis] = ValueAt(&m0, axis, base0, m0.seen);
            mind->at[axis] = now;
        }
        else if (mind->at[axis] > now)
        {
            mind->v[axis] = ValueAt(&m0, axis, base0, now);
            mind->at[axis] = now;
        }
    }
    if (mind->together > now)
        mind->together = now;
    mind->seen = now;
}

// ---- restless.ts ------------------------------------------------------------------------------------------------

// rate(): restlessPerH (1.2) x (1 + E/40 - C/40) points an hour, as 12 x (40 + E - C) / 400.
static s32 RateParts(const struct Mind *mind)
{
    s8 n[MIND_TRAITS];

    Mind_NatureOf(mind, n);
    return 40 + n[MIND_E] - n[MIND_C];      // 20..60, never 0
}

static s32 RestlessAt(const struct Mind *mind, s32 now)
{
    s32 dt = now - mind->together - RESTLESS_AFTER;

    if (dt <= 0)
        return 0;
    dt = Min(dt, LONG_AGO);
    return Clamp((dt * FX / HOUR) * 12 * RateParts(mind) / 400, 0, 10 * FX);
}

static s32 EngagementDrag(const struct Mind *mind, s32 now)
{
    // crossed: together + (restlessAfterH + restlessDragAt / rate) hours; 6 / (1.2 (40 + E - C) / 40) = 200 / (40 + E - C)
    s32 crossed = mind->together + RESTLESS_AFTER + RESTLESS_DRAG * 400 / 12 * HOUR / RateParts(mind);
    s32 dt = now - crossed;

    if (dt <= 0)
        return 0;
    return Min(dt, LONG_AGO) * FX / HOUR;   // restlessDragPerH: a point an hour
}

static s32 MoodValue(const struct Mind *mind, s32 axis, const s32 *base, s32 now)
{
    s32 v = ValueAt(mind, axis, base, now);

    return axis == MIND_ENGAGEMENT ? ClampMood(v - EngagementDrag(mind, now)) : v;
}

// ---- read.ts ----------------------------------------------------------------------------------------------------

void Mind_Read(const struct Mind *mind, s32 now, struct MindState *out)
{
    struct Mind m = *mind;
    s32 axis, t, seen[MIND_AXES], d[MIND_AXES];

    Mind_Settle(&m, now);
    Mind_NatureOf(&m, out->nature);
    for (t = 0; t < MIND_TRAITS; t++)
        out->species[t] = m.species[t];
    Mind_BaseOf(&m, out->base);
    for (axis = 0; axis < MIND_AXES; axis++)
    {
        out->mood[axis] = MoodValue(&m, axis, out->base, now);
        seen[axis] = out->mood[axis] - out->base[axis] / 2;     // 0.5 raw + 0.5 (raw - base)
        d[axis] = out->mood[axis] - out->base[axis];
    }
    out->restless = RestlessAt(&m, now);
    out->valence = Clamp((seen[MIND_GLAD] + seen[MIND_COMPANIONSHIP] + seen[MIND_BELONGING]
                        - seen[MIND_SAD] - seen[MIND_MAD] - seen[MIND_AFRAID]) / 30, -FX, FX);
    out->arousal = Clamp((seen[MIND_EXCITEMENT] + seen[MIND_AFRAID] + seen[MIND_MAD] + (2 * out->restless - 10 * FX)) / 30, -FX, FX);
    if (d[MIND_MAD] >= BLEND_AT && d[MIND_SAD] >= BLEND_AT)
        out->blend = MIND_BLEND_HURT;
    else if (d[MIND_SAD] >= BLEND_AT && d[MIND_COMPANIONSHIP] <= -BLEND_AT)
        out->blend = MIND_BLEND_HOMESICK;
    else if (d[MIND_AFRAID] >= BLEND_AT && d[MIND_ENGAGEMENT] >= BLEND_AT)
        out->blend = MIND_BLEND_IN_AWE;
    else
        out->blend = MIND_BLEND_NONE;
    out->thought = m.thought.on ? m.thought.axis : -1;
}

// ---- pack.ts ----------------------------------------------------------------------------------------------------

// A 48-bit number as three 16-bit limbs, least first: the moods' base-21 number is 36 bits, and agbcc's 64-bit
// arithmetic is a library call this does not need.
static void MulAdd(u32 *limb, u32 k, u32 add)
{
    u32 i, t, c = add;

    for (i = 0; i < 3; i++)
    {
        t = limb[i] * k + c;
        limb[i] = t & 0xFFFF;
        c = t >> 16;
    }
}

static u32 DivMod(u32 *limb, u32 k)
{
    s32 i;
    u32 t, r = 0;

    for (i = 2; i >= 0; i--)
    {
        t = (r << 16) | limb[i];
        limb[i] = t / k;
        r = t % k;
    }
    return r;
}

void Mind_Pack(const struct Mind *mind, s32 now, s32 nowTick, u8 beautyTop, u8 fillerBit0, struct MindPacked *out)
{
    struct Mind m = *mind;
    s32 base[MIND_AXES], i, left = 0, idle;
    u32 limb[3] = {0, 0, 0}, stamp, lo, rest, drift = 0, axis = 0, extra;

    Mind_Settle(&m, now);
    Mind_BaseOf(&m, base);
    for (i = MIND_AXES - 1; i >= 0; i--)
        MulAdd(limb, 21, RoundAwayFx(ValueAt(&m, i, base, now)) + 10);
    stamp = ((nowTick % MIND_STAMP_MOD) + MIND_STAMP_MOD) % MIND_STAMP_MOD;
    limb[2] |= stamp << 4;                              // payload bits 36-46
    lo = limb[0] | (limb[1] << 16);                     // payload bits 0-31
    rest = (lo >> 15) | (limb[2] << 17);                // payload bits 15-46: the contest's bits 16-47
    out->contest[0] = lo & 0xFF;
    out->contest[1] = ((lo >> 8) & 0x7F) | (beautyTop ? 0x80 : 0);   // bit 15 is FEEBAS's (T-471)
    out->contest[2] = rest & 0xFF;
    out->contest[3] = (rest >> 8) & 0xFF;
    out->contest[4] = (rest >> 16) & 0xFF;
    out->contest[5] = (rest >> 24) & 0xFF;

    for (i = MIND_TRAITS - 1; i >= 0; i--)
        drift = drift * 9 + (Clamp(m.drift[i], -4, 4) + 4);
    if (m.thought.on)
    {
        s32 ahead = HoldEnd(&m.thought) - now;

        left = ahead > 0 ? Min((ahead + T_RETURN - 1) / T_RETURN, 3) : 0;
        if (left)
            axis = m.thought.axis;
    }
    idle = Clamp((now - m.together) / MIND_TICK, 0, 63);
    extra = 1 | (drift << 1) | (axis << 17) | ((u32)left << 20) | ((u32)idle << 22);
    out->filler = (fillerBit0 & 1) | ((extra & 0x7FFF) << 1);
    out->ribbons = (extra >> 15) & 0x7FFF;
    out->flags = 0;
}

bool8 Mind_IsPacked(const struct MindPacked *p)
{
    return (p->filler >> 1) & 1;
}

// The old feelings (T-431: GLAD, MAD, SAD 0..100, CALM -100..100, a u16 stamp in tough and sheen), as they had faded
// by the old 3-hour half-life: 255 x 2^(-ticks / 18), as daemons_feelings.c's table had it; past a day, nothing.
static const u8 sOldFade[145] = {
    255, 245, 236, 227, 219, 210, 202, 195, 187, 180, 174, 167, 161, 155, 149, 143,
    138, 133, 128, 123, 118, 114, 109, 105, 101,  97,  94,  90,  87,  83,  80,  77,
     74,  72,  69,  66,  64,  61,  59,  57,  55,  53,  51,  49,  47,  45,  43,  42,
     40,  39,  37,  36,  34,  33,  32,  31,  30,  28,  27,  26,  25,  24,  23,  23,
     22,  21,  20,  19,  19,  18,  17,  17,  16,  15,  15,  14,  14,  13,  13,  12,
     12,  11,  11,  10,  10,  10,   9,   9,   9,   8,   8,   8,   7,   7,   7,   7,
      6,   6,   6,   6,   5,   5,   5,   5,   5,   4,   4,   4,   4,   4,   4,   4,
      3,   3,   3,   3,   3,   3,   3,   3,   3,   2,   2,   2,   2,   2,   2,   2,
      2,   2,   2,   2,   2,   2,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
      1,
};

// fromFeelings: a tenth each, CALM turned to afraid; rounded half away from zero.
static s32 OldTenth(s32 value, s32 fade)
{
    s32 x = value * fade;   // out of 255 x 10 points

    return Clamp(Sign(x) * ((2 * Abs(x) + 2550) / 5100), -10, 10);
}

static void FromLegacy(struct Mind *m, const u8 *b, s32 nowTick, s32 now)
{
    u32 stamp = b[4] | (b[5] << 8), age;
    s32 fade, calm, old[4], i;
    static const u8 sAxis[4] = { MIND_GLAD, MIND_MAD, MIND_SAD, MIND_AFRAID };

    if (!b[0] && !(b[1] & 0x7F) && !b[2] && !b[3] && !stamp)
        return;                                         // never felt anything: its nature
    age = (u32)(nowTick - (s32)stamp) & 0xFFFF;
    fade = age < ARRAY_COUNT(sOldFade) ? sOldFade[age] : 0;
    calm = b[3] > 127 ? b[3] - 256 : b[3];
    old[0] = OldTenth(b[0], fade);
    old[1] = OldTenth(b[1] & 0x7F, fade);
    old[2] = OldTenth(b[2], fade);
    old[3] = OldTenth(-calm, fade);
    for (i = 0; i < 4; i++)
    {
        if (old[i] != 0)
        {
            m->v[sAxis[i]] = old[i] * FX;
            m->at[sAxis[i]] = now;
        }
    }
    Mind_Settle(m, now);
}

void Mind_Unpack(const struct MindPacked *p, const s8 *species, s32 bond, s32 nowTick, s32 now, u8 clock, s32 atLeastTicks, struct Mind *out)
{
    u32 extra = ((p->filler >> 1) & 0x7FFF) | ((u32)(p->ribbons & 0x7FFF) << 15);
    u32 low16, rest, lo, limb[3], stamp, d, rounds;
    s32 age, atLeast, at, i;

    Mind_New(out, species, bond, now);
    if (!(extra & 1))
    {
        if ((p->flags & 1) && ((p->flags >> 1) & 1) == clock)
            FromLegacy(out, p->contest, nowTick, now);
        return;
    }
    low16 = p->contest[0] | ((p->contest[1] & 0x7F) << 8);
    rest = p->contest[2] | (p->contest[3] << 8) | (p->contest[4] << 16) | ((u32)p->contest[5] << 24);
    lo = low16 | (rest << 15);
    limb[0] = lo & 0xFFFF;
    limb[1] = lo >> 16;
    limb[2] = (rest >> 17) & 0xF;
    stamp = (rest >> 21) & (MIND_STAMP_MOD - 1);
    age = (((nowTick - (s32)stamp) % MIND_STAMP_MOD) + MIND_STAMP_MOD) % MIND_STAMP_MOD;
    atLeast = Clamp(atLeastTicks, 0, 1000000);
    if (age < atLeast)
        age += (atLeast - age + MIND_STAMP_MOD - 1) / MIND_STAMP_MOD * MIND_STAMP_MOD;
    at = now - age * MIND_TICK;

    d = (extra >> 1) & 0xFFFF;
    for (i = 0; i < MIND_TRAITS; i++)
    {
        out->drift[i] = (s32)(d % 9) - 4;
        d /= 9;
    }
    for (i = 0; i < MIND_AXES; i++)
    {
        out->v[i] = ((s32)DivMod(limb, 21) - 10) * FX;
        out->at[i] = at;
    }
    rounds = (extra >> 20) & 3;
    out->thought.on = rounds != 0;
    out->thought.axis = rounds ? (extra >> 17) & 7 : 0;
    out->thought.rounds = rounds;
    out->thought.since = at;
    out->together = at - (s32)((extra >> 22) & 63) * MIND_TICK;
    out->seen = at;
    Mind_Settle(out, now);
}
