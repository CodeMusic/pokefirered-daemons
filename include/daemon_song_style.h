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

#endif // GUARD_DAEMON_SONG_STYLE_H
