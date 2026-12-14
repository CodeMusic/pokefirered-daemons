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

// ------------------------------------------------------------------------------------------------- the player's side

// a SongPerf of zeros is the song at rest (the player's static is never initialised: docs/engine.md trap 2)
static u8 TempoOf(const struct SongPerf *perf)
{
    return (perf == NULL || perf->tempo == 0) ? 100 : perf->tempo;
}

s32 SongStyle_FrameAt(s32 half, u8 bpm, const struct SongPerf *perf)
{
    return half * 1800 * 100 / ((s32)bpm * TempoOf(perf));   // a half beat at bpm is 30 / bpm seconds
}

u16 SongStyle_Level(u16 volume, const struct SongPerf *perf)
{
    u32 v = (perf == NULL || perf->level == 0) ? volume : (u32)volume * perf->level / 100;

    return v > 256 ? 256 : v;
}

s32 SongStyle_StopAt(s32 start, s32 end, const struct SongPerf *perf)
{
    // 95 is the song as written: the harp's own decay. Shorter is a mood's (afraid 55, mad 80).
    if (perf == NULL || perf->length == 0 || perf->length >= 95)
        return -1;
    return start + (end - start) * perf->length / 100;
}

u8 SongStyle_Voices(const struct SongPerf *perf)
{
    return (perf == NULL || perf->voices == 0) ? 2 : perf->voices;
}

bool8 SongStyle_Harmony(const struct SongPerf *perf, bool8 learned)
{
    return learned && SongStyle_Voices(perf) == 3;
}

// held and drone strike the root once (today); a pulse strikes it each beat; broken goes root, fifth, octave, fifth;
// a walk steps to a key step below the next root on the root's last beat
u8 SongStyle_Strike(const struct SongPerf *perf, u8 beat, u8 beats, bool8 hasNext)
{
    static const u8 sBroken[4] = { SONG_STRIKE_ROOT, SONG_STRIKE_FIFTH, SONG_STRIKE_OCTAVE, SONG_STRIKE_FIFTH };

    if (perf == NULL || beat == 0 || beat >= beats || SongStyle_Voices(perf) == 1)
        return SONG_STRIKE_NONE;
    switch (perf->backing)
    {
    case SONG_BACK_PULSE:
        return SONG_STRIKE_ROOT;
    case SONG_BACK_BROKEN:
        return sBroken[beat % 4];
    case SONG_BACK_WALK:
        return (beat == beats - 1 && hasNext) ? SONG_STRIKE_APPROACH : SONG_STRIKE_NONE;
    default:
        return SONG_STRIKE_NONE;
    }
}
