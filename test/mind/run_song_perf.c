// T-831, SONGS OF THE MIND part B, Task 2: the player's side of src/daemon_song_style.c, which src/daemon_song.c times,
// levels and backs every note by. Run by `make mind-test`. Held to the plan's Review Focus 1, 2 and 4
// (DAEMONS docs/superpowers/plans/2026-12-13-songs-of-the-mind-game.md).
#include <stdio.h>
#include <string.h>
#include "gba/types.h"
#include "gba/defines.h"
#include "daemon_song_style.h"

#define CHECK(cond, ...) do { if (!(cond)) { failed++; if (failed <= 10) { printf("song perf: "); printf(__VA_ARGS__); printf("\n"); } } } while (0)

int RunSongPerf(void)
{
    int failed = 0, bpm, half, v, t, b, beat, next, i;
    struct SongPerf zero, rest, p;

    memset(&zero, 0, sizeof(zero));
    SongStyle_Rest(&rest);

    // 1. At rest, today's song exactly: the static's zeros and SongStyle_Rest both give today's frames (half * 1800 /
    //    bpm), today's volumes, no early stop, two voices, and nothing struck between the written roots.
    for (i = 0; i < 2; i++)
    {
        const struct SongPerf *r = i == 0 ? &zero : &rest;

        for (bpm = 40; bpm <= 200; bpm++)
            for (half = 0; half <= 1024; half++)
                CHECK(SongStyle_FrameAt(half, bpm, r) == half * 1800 / bpm, "rest %d: frame of half %d at %d bpm", i, half, bpm);
        for (v = 0; v <= 256; v++)
            CHECK(SongStyle_Level(v, r) == v, "rest %d: volume %d", i, v);
        CHECK(SongStyle_StopAt(10, 40, r) == -1, "rest %d: a learned note stopped early", i);
        CHECK(SongStyle_Voices(r) == 2, "rest %d: voices", i);
        CHECK(!SongStyle_Harmony(r, TRUE), "rest %d: a harmony", i);
        for (beat = 0; beat < 8; beat++)
            CHECK(SongStyle_Strike(r, beat, 8, TRUE) == SONG_STRIKE_NONE, "rest %d: a strike on beat %d", i, beat);
    }

    // 2. The summon survives every tempo: PLAY's Listen reads pitches only, so the opening matches whenever every note
    //    still starts, in order, on a frame of its own. A half beat never shares a frame with the next, 75..125%.
    for (t = 75; t <= 125; t += 25)
    {
        p = rest;
        p.tempo = t;
        for (bpm = 40; bpm <= 200; bpm++)
            for (half = 0; half < 1024; half++)
                CHECK(SongStyle_FrameAt(half + 1, bpm, &p) > SongStyle_FrameAt(half, bpm, &p),
                      "tempo %d: halves %d and %d share a frame at %d bpm", t, half, half + 1, bpm);
    }
    p = rest;
    p.tempo = 125;
    CHECK(SongStyle_FrameAt(96, 96, &p) < SongStyle_FrameAt(96, 96, &rest), "125%% is not faster");
    p.tempo = 75;
    CHECK(SongStyle_FrameAt(96, 96, &p) > SongStyle_FrameAt(96, 96, &rest), "75%% is not slower");

    // 4. The harmony never sounds under a static note, whatever the voices.
    for (v = 0; v <= 3; v++)
    {
        p = rest;
        p.voices = v;
        CHECK(!SongStyle_Harmony(&p, FALSE), "a harmony under a static note at %d voices", v);
        CHECK(SongStyle_Harmony(&p, TRUE) == (v == 3), "harmony at %d voices", v);
    }

    // volume: scaled, and never above 256
    p = rest;
    p.level = 130;
    CHECK(SongStyle_Level(256, &p) == 256 && SongStyle_Level(100, &p) == 130, "level 130");
    p.level = 60;
    CHECK(SongStyle_Level(200, &p) == 120, "level 60");

    // length: a learned note stops early only below 95%, and inside its own frames
    p = rest;
    p.length = 55;
    CHECK(SongStyle_StopAt(100, 200, &p) == 155, "length 55");
    p.length = 100;
    CHECK(SongStyle_StopAt(100, 200, &p) == -1, "length 100 stops early");

    // the backings, on a written root two beats long (every song today) and one of four
    for (b = SONG_BACK_HELD; b <= SONG_BACK_WALK; b++)
        for (next = 0; next < 2; next++)
        {
            p = rest;
            p.backing = b;
            CHECK(SongStyle_Strike(&p, 0, 2, next) == SONG_STRIKE_NONE, "backing %d strikes on the root's own beat", b);
            beat = SongStyle_Strike(&p, 1, 2, next);
            switch (b)
            {
            case SONG_BACK_PULSE:  CHECK(beat == SONG_STRIKE_ROOT, "pulse"); break;
            case SONG_BACK_BROKEN: CHECK(beat == SONG_STRIKE_FIFTH, "broken"); break;
            case SONG_BACK_WALK:   CHECK(beat == (next ? SONG_STRIKE_APPROACH : SONG_STRIKE_NONE), "walk"); break;
            default:               CHECK(beat == SONG_STRIKE_NONE, "held or drone strikes"); break;
            }
            p.voices = 1;
            CHECK(SongStyle_Strike(&p, 1, 2, next) == SONG_STRIKE_NONE, "one voice still backed (%d)", b);
        }
    p = rest;
    p.backing = SONG_BACK_BROKEN;
    CHECK(SongStyle_Strike(&p, 2, 4, TRUE) == SONG_STRIKE_OCTAVE && SongStyle_Strike(&p, 3, 4, TRUE) == SONG_STRIKE_FIFTH,
          "broken over four beats");
    p.backing = SONG_BACK_WALK;
    CHECK(SongStyle_Strike(&p, 2, 4, TRUE) == SONG_STRIKE_NONE && SongStyle_Strike(&p, 3, 4, TRUE) == SONG_STRIKE_APPROACH,
          "walk over four beats");

    printf("song perf: %s\n", failed ? "FAILED" : "all held");
    return failed;
}
