#ifndef GUARD_DAEMON_SONG_STYLE_H
#define GUARD_DAEMON_SONG_STYLE_H

// T-831, SONGS OF THE MIND part B (DAEMONS docs/superpowers/plans/2026-12-13-songs-of-the-mind-game.md): how a daemon's
// own song is performed in the game -- the companion's psyche/songstyle.ts, as far as the GBA plays it. Its nature sets
// how many voices sing and how the bass is played; its mood sets the tempo, the volume and how long each note sounds.
// The notes, the hook, the static and the key never change. Held to the TypeScript by test/mind/song_cases.h
// (`make mind-test`). Integer only. Every number DRAFT.

#include "daemons_mind.h"

enum { SONG_BACK_HELD, SONG_BACK_DRONE, SONG_BACK_BROKEN, SONG_BACK_PULSE, SONG_BACK_WALK };

struct SongPerf
{
    u8 tempo;       // percent of the written tempo, 75..125
    u8 level;       // percent of the written volume, 60..130
    u8 length;      // percent of a learned note it sounds, 55..100 (95 as written)
    u8 voices:2;    // 1 the tune alone, 2 the tune and its bass, 3 with a harmony a third below
    u8 backing:3;   // SONG_BACK_*
    u8 unused:3;
};

// The song as written: 100% tempo and volume, 95% length, two voices, the bass held.
void SongStyle_Rest(struct SongPerf *out);
// `nature` five s8 (gDaemonNatures' row); `state` the singer's mind now, or NULL for its nature alone (calm).
void SongStyle_Of(const s8 *nature, const struct MindState *state, struct SongPerf *out);

// The player's side (src/daemon_song.c). A SongPerf of all zeros is the song at rest, as written, so the player's
// uninitialised static needs no setting (docs/engine.md trap 2), and every one of these gives today's numbers for it.

// The frame a part's half beat `half` starts on, at `bpm` and the performed tempo (at rest: half * 1800 / bpm).
s32 SongStyle_FrameAt(s32 half, u8 bpm, const struct SongPerf *perf);
// A voice's volume at the performed level, never above 256 (at rest: `volume`).
u16 SongStyle_Level(u16 volume, const struct SongPerf *perf);
// The frame a learned note sounding from `start` to `end` stops on, or -1 when it rings as written (length 95 or more).
s32 SongStyle_StopAt(s32 start, s32 end, const struct SongPerf *perf);
// How many voices sing: 1, 2 or 3.
u8 SongStyle_Voices(const struct SongPerf *perf);
// Whether a harmony a third below sounds under a note: three voices, and only under a learned note (a static note's
// chord has SE1).
bool8 SongStyle_Harmony(const struct SongPerf *perf, bool8 learned);

// What the bass strikes on beat `beat` (1 or later) of a written root `beats` beats long: the written root itself is
// struck on beat 0 as today. `hasNext` says another root follows it in the part.
enum { SONG_STRIKE_NONE, SONG_STRIKE_ROOT, SONG_STRIKE_FIFTH, SONG_STRIKE_OCTAVE, SONG_STRIKE_APPROACH };
u8 SongStyle_Strike(const struct SongPerf *perf, u8 beat, u8 beats, bool8 hasNext);

#endif // GUARD_DAEMON_SONG_STYLE_H
