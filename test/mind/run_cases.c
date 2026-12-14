// T-849: ONE MIND's shared cases, run on the host against the game's C port (src/daemons_mind.c). The cases are the
// companion's (daemons-companion server/test/mind/cases.json), made into test/mind/cases.h by DAEMONS'
// tools/mind_port.py. `make mind-test` builds and runs this. A case marked slow (the extreme record: slow drift,
// healing) needs what only the full profile works out, and is skipped. One marked full runs: the mind in RAM keeps the
// thought (only its why's words are dropped), and no case here reads a cause. Then test/mind/fuzz.h's random minds,
// the companion's core's readings at every step, so the port is held to far more than the cases name.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gba/types.h"
#include "gba/defines.h"
#include "daemons_mind.h"

enum { MIND_X_MOOD, MIND_X_BASE, MIND_X_NATURE, MIND_X_SPECIES, MIND_X_RESTLESS, MIND_X_VALENCE, MIND_X_AROUSAL,
       MIND_X_BLEND, MIND_X_THOUGHT };

struct MindExpect { u8 what; s8 index; s32 want; };
struct MindCaseStep { s32 at; u8 hasEvent; struct MindEvent event; u8 roundTrip; u8 nExpect; const struct MindExpect *expect; };
struct MindCase { const char *name; s8 species[MIND_TRAITS]; s32 start; u8 full; u8 slow; u8 nSteps; const struct MindCaseStep *steps; };
struct MindPackCase { const char *name; s8 species[MIND_TRAITS]; u8 nSteps; const struct MindCaseStep *steps; s32 at; s32 tick;
                      u8 beautyTop, fillerBit0; u8 contest[6]; u16 filler; u16 ribbons; };

struct MindFuzzStep { s32 at; u8 hasEvent; struct MindEvent event; u8 roundTrip; s32 expect[18]; };
struct MindFuzzCase { s8 species[MIND_TRAITS]; s32 start; };

#include "cases.h"
#include "fuzz.h"

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define FX_TO_THOUSANDTHS(x) ((s32)(((long long)(x) * 1000) / MIND_FX))

static const char *const sWhat[] = { "mood", "base", "nature", "species", "restless", "valence", "arousal", "blend", "thought" };

static s32 Got(const struct MindState *s, const struct MindExpect *x)
{
    switch (x->what)
    {
    case MIND_X_MOOD:     return FX_TO_THOUSANDTHS(s->mood[x->index]);
    case MIND_X_BASE:     return FX_TO_THOUSANDTHS(s->base[x->index]);
    case MIND_X_NATURE:   return s->nature[x->index] * 1000;
    case MIND_X_SPECIES:  return s->species[x->index] * 1000;
    case MIND_X_RESTLESS: return FX_TO_THOUSANDTHS(s->restless);
    case MIND_X_VALENCE:  return FX_TO_THOUSANDTHS(s->valence);
    case MIND_X_AROUSAL:  return FX_TO_THOUSANDTHS(s->arousal);
    case MIND_X_BLEND:    return s->blend * 1000;
    default:              return s->thought * 1000;
    }
}

static void Run(const struct MindCaseStep *step, struct Mind *mind, const s8 *species)
{
    if (step->hasEvent)
        Mind_Push(mind, &step->event, step->at);
    else
        Mind_Settle(mind, step->at);
    if (step->roundTrip)
    {
        struct MindPacked p;
        s32 tick = step->at / MIND_TICK;

        Mind_Pack(mind, step->at, tick, 0, 0, &p);
        Mind_Unpack(&p, species, 0, tick, step->at, 0, 0, mind);
    }
}

int RunSongCases(void);   // T-831: run_song_cases.c
int RunSongPerf(void);    // T-831: run_song_perf.c

int main(int argc, char **argv)
{
    int c, s, x, failed = 0, ran = 0, skipped = 0;
    bool8 verbose = argc > 1 && !strcmp(argv[1], "-v");

    for (c = 0; c < COUNT(sCases); c++)
    {
        const struct MindCase *mc = &sCases[c];
        struct Mind mind;
        bool8 ok = TRUE;

        if (mc->slow)
        {
            skipped++;
            if (verbose)
                printf("skip  %s (%s)\n", mc->name, "slow");
            continue;
        }
        ran++;
        Mind_New(&mind, mc->species, 0, mc->start);
        for (s = 0; s < mc->nSteps; s++)
        {
            const struct MindCaseStep *step = &mc->steps[s];
            struct MindState st;

            Mind_Settle(&mind, step->at);
            Run(step, &mind, mc->species);
            Mind_Read(&mind, step->at, &st);
            for (x = 0; x < step->nExpect; x++)
            {
                s32 got = Got(&st, &step->expect[x]), want = step->expect[x].want;

                if (labs((long)(got - want)) > 10)
                {
                    printf("FAIL  %s, step %d: %s[%d] is %.3f, not %.3f\n", mc->name, s, sWhat[step->expect[x].what],
                           step->expect[x].index, got / 1000.0, want / 1000.0);
                    ok = FALSE;
                }
            }
        }
        if (!ok)
            failed++;
        else if (verbose)
            printf("ok    %s\n", mc->name);
    }
    for (c = 0; c < COUNT(sPacks); c++)
    {
        const struct MindPackCase *pc = &sPacks[c];
        struct Mind mind;
        struct MindPacked p;

        ran++;
        Mind_New(&mind, pc->species, 0, pc->nSteps ? pc->steps[0].at : 0);
        for (s = 0; s < pc->nSteps; s++)
        {
            Mind_Settle(&mind, pc->steps[s].at);
            Run(&pc->steps[s], &mind, pc->species);
        }
        Mind_Pack(&mind, pc->at, pc->tick, pc->beautyTop, pc->fillerBit0, &p);
        if (memcmp(p.contest, pc->contest, 6) || p.filler != pc->filler || p.ribbons != pc->ribbons)
        {
            printf("FAIL  packs: %s: %d %d %d %d %d %d / %u / %u, not %d %d %d %d %d %d / %u / %u\n", pc->name,
                   p.contest[0], p.contest[1], p.contest[2], p.contest[3], p.contest[4], p.contest[5], p.filler, p.ribbons,
                   pc->contest[0], pc->contest[1], pc->contest[2], pc->contest[3], pc->contest[4], pc->contest[5], pc->filler, pc->ribbons);
            failed++;
        }
        else
        {
            struct Mind back;
            struct MindPacked again;

            // and back: unpacked at the same moment and packed again, the same bytes
            Mind_Unpack(&p, pc->species, 0, pc->tick, pc->at, 0, 0, &back);
            Mind_Pack(&back, pc->at, pc->tick, pc->beautyTop, pc->fillerBit0, &again);
            if (memcmp(&again.contest, &p.contest, 6) || again.filler != p.filler || again.ribbons != p.ribbons)
            {
                printf("FAIL  packs: %s does not survive a round trip\n", pc->name);
                failed++;
            }
            else if (verbose)
                printf("ok    packs: %s\n", pc->name);
        }
    }
    // the random minds: ten steps each, every reading compared
    for (c = 0; c < COUNT(sFuzz); c++)
    {
        struct Mind mind;
        bool8 ok = TRUE;

        ran++;
        Mind_New(&mind, sFuzz[c].species, 0, sFuzz[c].start);
        for (s = 0; s < 10; s++)
        {
            const struct MindFuzzStep *f = &sFuzzSteps[c * 10 + s];
            struct MindCaseStep step;
            struct MindState st;
            s32 got[18];

            step.at = f->at;
            step.hasEvent = f->hasEvent;
            step.event = f->event;
            step.roundTrip = f->roundTrip;
            Mind_Settle(&mind, f->at);
            Run(&step, &mind, sFuzz[c].species);
            Mind_Read(&mind, f->at, &st);
            for (x = 0; x < MIND_AXES; x++)
                got[x] = FX_TO_THOUSANDTHS(st.mood[x]);
            for (x = 0; x < MIND_TRAITS; x++)
                got[8 + x] = st.nature[x] * 1000;
            got[13] = FX_TO_THOUSANDTHS(st.restless);
            got[14] = FX_TO_THOUSANDTHS(st.valence);
            got[15] = FX_TO_THOUSANDTHS(st.arousal);
            got[16] = st.blend * 1000;
            got[17] = st.thought * 1000;
            for (x = 0; x < 18; x++)
            {
                if (labs((long)(got[x] - f->expect[x])) > 10)
                {
                    printf("FAIL  random mind %d, step %d: reading %d is %.3f, not %.3f\n", c, s, x, got[x] / 1000.0, f->expect[x] / 1000.0);
                    ok = FALSE;
                }
            }
        }
        if (!ok)
            failed++;
    }
    printf("mind-test: %d ran, %d skipped (slow), %d failed\n", ran, skipped, failed);
    failed += RunSongCases();   // T-831, SONGS OF THE MIND part B (run_song_cases.c)
    failed += RunSongPerf();    // T-831, part B Task 2: the player's side (run_song_perf.c)
    return failed != 0;
}
