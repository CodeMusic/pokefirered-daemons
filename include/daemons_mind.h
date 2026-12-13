#ifndef GUARD_DAEMONS_MIND_H
#define GUARD_DAEMONS_MIND_H

#include "gba/types.h"

// T-849 (DAEMONS docs/superpowers/plans/2026-12-13-one-mind-game.md; T-831): ONE MIND's core, ported to C. The rules
// are the companion's (daemons-companion server/src/psyche/mind/, the TypeScript every platform shares); each function
// here names its twin. Where the two disagree, the TypeScript is right and this is fixed. Held to the same shared cases
// by `make mind-test`, which runs this file on the host.
//
// What the game keeps is the compact profile: the eight moods and their stamp, drift, the thought without its why, and
// time alone for RESTLESS. No causes, no extreme-time record: slow drift and healing are the companion's (part 5).
//
// Integer only (agbcc's float is soft and slow): a mood is an s32 in MIND_FX of a point, a time an s32 in seconds.
// Nothing here touches the GBA: daemons_mind_record.c is the record, the clock and the hooks.

#define MIND_FX             4096                // a point of mood (finer would overflow the fade's product)
#define MIND_AXES           8
#define MIND_TRAITS         5
#define MIND_TICK           600                 // seconds: the game's 10-minute tick
#define MIND_STAMP_MOD      2048                // ticks: 14 days and a bit
#define MIND_AT_NOW         (-2147483647 - 1)   // an event's time when it has none: now

// The eight moods, in the order every platform packs them.
enum { MIND_GLAD, MIND_MAD, MIND_SAD, MIND_AFRAID, MIND_COMPANIONSHIP, MIND_BELONGING, MIND_ENGAGEMENT, MIND_EXCITEMENT };
// The five traits.
enum { MIND_O, MIND_C, MIND_E, MIND_A, MIND_N };
// The blends (State's `blend`).
enum { MIND_BLEND_NONE, MIND_BLEND_HOMESICK, MIND_BLEND_IN_AWE, MIND_BLEND_HURT };

// An event's flags. A game event's come from its kind's row (constants/daemons_mind_kinds.h).
#define MIND_EV_TOGETHER    (1 << 0)    // done together: RESTLESS starts again
#define MIND_EV_TRAUMA      (1 << 1)    // moves a trait at once
#define MIND_EV_NOVEL       (1 << 2)    // somewhere new: an open daemon is drawn in more
#define MIND_EV_RESOLVED    (1 << 3)    // talked through: ends the thought
#define MIND_EV_WHY         (1 << 4)    // has a why, so it may start a thought (the game's every moment has one: its kind)
#define MIND_EV_TALK        (1 << 5)    // talk (the TypeScript's kind "chat"): never a trauma

struct MindThought
{
    u8 on;
    u8 axis;
    u8 rounds;
    s32 since;
};

// A mind in RAM (the TypeScript's Mind, less what the compact profile cannot keep).
struct Mind
{
    s8 species[MIND_TRAITS];
    s8 drift[MIND_TRAITS];
    s32 bond;                   // 0..10 points, in MIND_FX: friendship, which only raises belonging's base
    s32 v[MIND_AXES];           // each mood at its stamp, MIND_FX
    s32 at[MIND_AXES];          // ... and the stamp
    struct MindThought thought;
    s32 together;               // when anything was last done together
    s32 seen;                   // when it was last settled
    s32 drifted[MIND_TRAITS];   // when a trait last moved (RAM only: the record does not keep it)
    u8 driftedSet;              // which of drifted[] are known, a bit a trait
};

struct MindEvent
{
    s32 at;                     // when it happened, or MIND_AT_NOW
    s16 shifts[MIND_AXES];      // hundredths of a point
    u16 flags;                  // MIND_EV_*
    u8 eases;                   // T-831 (the dreams plan, call A): rounds a night takes off the thought
};

// What every platform reads back (the TypeScript's State, less causes).
struct MindState
{
    s8 nature[MIND_TRAITS];
    s8 species[MIND_TRAITS];
    s32 mood[MIND_AXES];        // MIND_FX
    s32 base[MIND_AXES];        // MIND_FX, whole points
    s32 restless;               // 0..10, MIND_FX
    s32 valence;                // -1..1, MIND_FX
    s32 arousal;                // -1..1, MIND_FX
    u8 blend;                   // MIND_BLEND_*
    s8 thought;                 // its axis, or -1
};

// The record's bytes (pack.ts' Packed): the six contest bytes, Substruct0's filler, the five ribbon ranks as one
// 15-bit number (cool in bits 0-2 ... tough in 12-14), and unusedRibbons (bit 0 INIT, bit 1 the clock).
struct MindPacked
{
    u8 contest[6];
    u16 filler;
    u16 ribbons;
    u8 flags;
};

void Mind_New(struct Mind *mind, const s8 *species, s32 bond, s32 now);                        // mindNew
void Mind_Settle(struct Mind *mind, s32 now);                                                   // mindSettle
void Mind_Push(struct Mind *mind, const struct MindEvent *e, s32 now);                          // mindPush
void Mind_Read(const struct Mind *mind, s32 now, struct MindState *out);                        // mindRead
void Mind_Pack(const struct Mind *mind, s32 now, s32 nowTick, u8 beautyTop, u8 fillerBit0, struct MindPacked *out);   // mindPack
// mindUnpack: `clock` is the clock now (0 play time, 1 the cartridge's); `atLeastTicks` a lower bound on the stamp's age.
void Mind_Unpack(const struct MindPacked *p, const s8 *species, s32 bond, s32 nowTick, s32 now, u8 clock, s32 atLeastTicks, struct Mind *out);
bool8 Mind_IsPacked(const struct MindPacked *p);                                                 // its format bit
void Mind_BaseOf(const struct Mind *mind, s32 *base);                                           // baseOf
s32 Mind_ValueAt(const struct Mind *mind, u8 axis, s32 now);                                    // valueAt, at its own base
void Mind_NatureOf(const struct Mind *mind, s8 *nature);                                        // natureOf

#endif // GUARD_DAEMONS_MIND_H
