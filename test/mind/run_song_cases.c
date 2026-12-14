// T-831, SONGS OF THE MIND part B: the game's song style and performance (src/daemon_song_style.c) against the
// companion's psyche/songstyle.ts, case by case (test/mind/song_cases.h, made by DAEMONS tools/mind_port.py). Voices and
// backing must match exactly; tempo, level and length within a point. Run by `make mind-test`.
#include <stdio.h>
#include "gba/types.h"
#include "gba/defines.h"
#include "daemon_song_style.h"

struct SongCase { s8 nature[MIND_TRAITS]; u8 calm; s8 mood[MIND_AXES]; s8 base[MIND_AXES]; u8 restless; s16 expect[5]; };
#include "song_cases.h"

static int Off(int a, int b)
{
    return a > b ? a - b : b - a;
}

int RunSongCases(void)
{
    int i, a, failed = 0, n = sizeof(sSongCases) / sizeof(sSongCases[0]);

    for (i = 0; i < n; i++)
    {
        const struct SongCase *c = &sSongCases[i];
        struct MindState st;
        struct SongPerf p;

        for (a = 0; a < MIND_AXES; a++)
        {
            st.mood[a] = c->mood[a] * (MIND_FX / 4);
            st.base[a] = c->base[a] * MIND_FX;
        }
        st.restless = c->restless * (MIND_FX / 4);
        SongStyle_Of(c->nature, c->calm ? NULL : &st, &p);
        if (p.voices != c->expect[0] || p.backing != c->expect[1] || Off(p.tempo, c->expect[2]) > 1
            || Off(p.level, c->expect[3]) > 1 || Off(p.length, c->expect[4]) > 0)
        {
            printf("song case %d: got voices %d backing %d tempo %d level %d length %d; want %d %d %d %d %d\n", i, p.voices,
                   p.backing, p.tempo, p.level, p.length, c->expect[0], c->expect[1], c->expect[2], c->expect[3], c->expect[4]);
            failed++;
        }
    }
    printf("song cases: %d ran, %d failed\n", n, failed);
    return failed;
}
