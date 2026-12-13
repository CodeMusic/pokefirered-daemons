#include "gba/types.h"
#include "gba/defines.h"
#include "daemon_song_style.h"

// T-831, SONGS OF THE MIND part B: the companion's psyche/songstyle.ts styleOf (voices, backing, bend) and
// performanceOf (tempo, level, length), in integers, as include/daemon_song_style.h says. Each rule names its line there.

// styleOf's ten families, by trait and end (low, high), as the backing each plays: chamber, lullaby and bossa nova held;
// folk a drone; baroque broken; pop and punk a pulse; jazz, lo-fi and blues walking
static const u8 sBackingOf[MIND_TRAITS][2] =
{
    [MIND_O] = { SONG_BACK_DRONE, SONG_BACK_WALK },     // folk, jazz
    [MIND_C] = { SONG_BACK_WALK, SONG_BACK_BROKEN },    // lo-fi, baroque
    [MIND_E] = { SONG_BACK_HELD, SONG_BACK_PULSE },     // chamber, pop
    [MIND_A] = { SONG_BACK_PULSE, SONG_BACK_HELD },     // punk, lullaby
    [MIND_N] = { SONG_BACK_HELD, SONG_BACK_WALK },      // bossa nova, blues
};

static s32 Clamp(s32 x, s32 lo, s32 hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static s32 Abs(s32 x)
{
    return x < 0 ? -x : x;
}

// x / d rounded half away from zero, as Math.round rounds the results the cases compare (d > 0)
static s32 Round(s32 x, s32 d)
{
    return x >= 0 ? (x + d / 2) / d : -((-x + d / 2) / d);
}

void SongStyle_Rest(struct SongPerf *out)
{
    out->tempo = 100;
    out->level = 100;
    out->length = 95;
    out->voices = 2;
    out->backing = SONG_BACK_HELD;
    out->unused = 0;
}

void SongStyle_Of(const s8 *nature, const struct MindState *state, struct SongPerf *out)
{
    s32 t, top = 0, bend, seen[MIND_AXES], push, level, best, i;

    SongStyle_Rest(out);
    // styleOf: the strongest trait by its size (ties in O C E A N order) chooses the family; all zeros, chamber's held
    for (t = 1; t < MIND_TRAITS; t++)
        if (Abs(nature[t]) > Abs(nature[top]))
            top = t;
    out->backing = nature[top] == 0 ? SONG_BACK_HELD : sBackingOf[top][nature[top] < 0 ? 0 : 1];
    out->voices = nature[MIND_E] <= -4 ? 1 : nature[MIND_E] >= 4 ? 3 : 2;
    // bend = clamp(1 + N / 20 - C / 40, 0.5, 1.5), in thousandths
    bend = Clamp(1000 + 50 * nature[MIND_N] - 25 * nature[MIND_C], 500, 1500);
    if (state == NULL)
        return;

    // performanceOf: what a face shows, mood - base / 2 (MIND_FX)
    for (i = 0; i < MIND_AXES; i++)
        seen[i] = state->mood[i] - state->base[i] / 2;
    // push = (excitement + mad + afraid) / 15 - (sad + max(0, -excitement)) / 10, over 30; tempo = 1 + 0.25 clamp(push bend)
    push = (2 * (seen[MIND_EXCITEMENT] + seen[MIND_MAD] + seen[MIND_AFRAID])
            - 3 * (seen[MIND_SAD] + (seen[MIND_EXCITEMENT] < 0 ? -seen[MIND_EXCITEMENT] : 0))) / 30;
    push = Clamp(push * bend / 1000, -MIND_FX, MIND_FX);
    out->tempo = 100 + Round(25 * push, MIND_FX);
    // level = clamp(1 + bend (0.03 (mad + excitement) - 0.03 (sad + afraid)), 0.6, 1.3)
    level = (seen[MIND_MAD] + seen[MIND_EXCITEMENT] - seen[MIND_SAD] - seen[MIND_AFRAID]) / 16;   // in 256ths of a point
    out->level = Clamp(100 + Round(3 * level * bend, 256 * 1000), 60, 130);
    // the strongest of afraid (staccato), mad (accented) and glad or companionship (legato), once it is 4 or more
    best = 4 * MIND_FX - 1;
    if (seen[MIND_AFRAID] > best)
        best = seen[MIND_AFRAID], out->length = 55;
    if (seen[MIND_MAD] > best)
        best = seen[MIND_MAD], out->length = 80;
    t = seen[MIND_GLAD] > seen[MIND_COMPANIONSHIP] ? seen[MIND_GLAD] : seen[MIND_COMPANIONSHIP];
    if (t > best)
        out->length = 100;
}
