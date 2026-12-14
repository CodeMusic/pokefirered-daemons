#ifndef GUARD_DAEMON_SONG_H
#define GUARD_DAEMON_SONG_H

// T-595: a daemon's SONG in the engine (src/daemon_song.c; the songs are T-594's, DAEMONS tools/gensongs.py --write
// writes src/data/daemon_songs.h). A form's song is its line's parts so far, oldest first; each part is learned from
// the experience between the level its form begins and the level it is perfect at, and a note not yet learned is
// sung as STATIC CLOSING ON THE NOTE. DRAFT.

#define SONG_SHARE_WHOLE 255   // a share of a part (0..255): every note learned

// Start's modes
#define SONG_LINE       0      // the whole line's song, the earlier parts whole and the last at its share
#define SONG_OWN_PART   1      // only the form's own part (the evolution scene)
#define SONG_ALLUSION   2      // with SONG_OWN_PART: only its opening, as its learning begins (a next form's hint)
#define SONG_SHINY      4      // T-602: as a shiny sings it -- its kind's song, a few notes moved toward its colours
#define SONG_ALMOST     8      // T-613: with SONG_OWN_PART: its hook alone, flat (a hook played in the wrong key)
#define SONG_NO_CHORUS  16     // T-613: never its hidden chorus (a form nobody holds, sung whole in the INDEX)

// T-596: THE WISH TO SING. A daemon near its evolution hums one bar of its own part, quietly under the map's music
// (the follower, src/daemons_follower.c); each note it sings can be read back as it sounds, to draw it.
#define SONG_WISH_FROM  160    // its own part's share from which it wishes to sing (of 255: five-eighths learned)

bool8 DaemonSong_Has(u16 species);
struct SongPerf;      // T-831: include/daemon_song_style.h
struct BoxPokemon;
// FALSE: no song for it (play its cry instead). T-831: `perf` how it is performed (DaemonSong_PerfOf), NULL as written.
bool8 DaemonSong_Start(u16 species, u8 share, u8 mode, const struct SongPerf *perf);
// T-831, SONGS OF THE MIND: how `species` is sung by `singer` (a held daemon: its nature and its mind now), or by no one
// held (NULL: its nature alone, calm).
void DaemonSong_PerfOf(struct BoxPokemon *singer, u16 species, struct SongPerf *out);
bool8 DaemonSong_IsPlaying(void);
void DaemonSong_Stop(void);
u8 DaemonSong_ShareOf(u16 species, u32 exp);               // its own part, learned from its experience
u8 DaemonSong_MonShare(struct Pokemon *mon);
u8 DaemonSong_MonMode(struct Pokemon *mon);                // T-602: SONG_SHINY for a shiny, else 0 (or it into a mode)
bool8 DaemonSong_GrowsOn(u16 species);                     // a form after it: it is still learning something new
// The INDEX's SONG: a held daemon of the species sings as it knows it (the party first, then the boxes), a shiny as a
// shiny sings (T-602); a form nobody holds -- a past form, or one only seen -- is sung whole. Pressed again, it stops.
void DaemonSong_PlayForIndex(u16 species);

// T-596: how much it wishes to sing, 0 (not at all: an egg, a final form, under SONG_WISH_FROM) to 255 (perfect).
u8 DaemonSong_Wish(struct Pokemon *mon);
// One bar of its own part as it knows it: the bar it is learning, or now and then one it has already, by `seed`.
bool8 DaemonSong_Hum(u16 species, u8 share, u16 seed, bool8 shiny, const struct SongPerf *perf);   // T-602: shiny, as a shiny hums it
bool8 DaemonSong_IsHumming(void);
// The note sounding: a number new with every note, its pitch heard this frame and its true pitch (semitones from middle
// C), and how near it is to learned (0..255, or -1: learned). FALSE when nothing is sung.
bool8 DaemonSong_Heard(u16 *serial, s16 *heard, s16 *truePitch, s16 *near);
// T-597: COLOUR BY SONG. How much of each of its 16 palette slots' colour a form shows at this share of its own part,
// in 256ths (SONG_COLOUR_KEEP_LOW .. 256; slot 0 and every slot not tied to a note: 256).
void DaemonSong_ColourKeeps(u16 species, u8 share, u16 *keeps);
// `later` is a form after `earlier` in its line (its song continues earlier's parts)
bool8 DaemonSong_Continues(u16 earlier, u16 later);
// T-598: PLAY A DAEMON'S SONG AND IT COMES. After every note in PLAY (play.c's Listen, once no SONGBOOK song matched):
// KEY the wheel's key (0 C .. 11 B), RING the last COUNT notes played (semitones from middle C, oldest first). The
// summon's script when they end with the opening of a daemon the INDEX has seen (VAR_0x8004 its species, its SUMMONED
// bit set), else NULL.
const u8 *DaemonSong_Listen(u8 key, const s8 *ring, u8 count);
// T-613: a summoned daemon sings its whole song, as a held one knows it (one nobody holds: its own verse unlearned)
bool8 DaemonSong_StartSummoned(u16 species);
void DaemonSong_SingAlmost(void);                  // special: VAR_0x8004's hook, flat (waitstate)
// T-610: what a song (not a hum) is singing, for its words (src/daemon_song_words.c). FALSE when nothing is sung.
struct DaemonSongSinging
{
    const u8 (*notes)[3];   // its part's notes: [MIDI key, half beats, the share at which it is learned]
    u16 species;            // the verse's form, or in a chorus the final form whose chorus it is
    s16 chorusRun;          // a chorus: its run in the chorus table; a verse: -1
    s16 run;                // which part of the song: new with each verse and chorus
    u8 noteCount;
    u8 begun;               // its notes begun so far
    u8 share;               // how much of the part is learned (SONG_SHARE_WHOLE: all of it)
    u8 tonic, minor;
};
bool8 DaemonSong_Singing(struct DaemonSongSinging *now);
const u8 *DaemonSong_Quotation(u16 species);        // T-599's QUOTATION, or NULL (every one, until it lands)
const u8 *DaemonSong_IndexQuotation(u16 species);   // ...only once it has come to its song: the INDEX's
#if DAEMONS_DEBUG
u32 DaemonSong_ExpAtShare(u16 species, u8 share);   // DEBUG -> FOLLOWER: the experience its part is this far at
#endif

#endif // GUARD_DAEMON_SONG_H
