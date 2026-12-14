// T-595: a daemon's SONG in the engine (DAEMONS vision 9.36; the user, 2026-11-18). DRAFT.
//
// "in the index you can still look at a past form and hear its song ... if the current form hasn't reached maturity
// ... its song as it is at that point in time"; "When any daemon evolves in the game you get to hear its song, after
// it sings its song perfectly it then changes into the new form." The songs are T-594's (DAEMONS tools/gensongs.py),
// written here as one table by its --write (src/data/daemon_songs.h).
//
// THE PLAYER is a task, a frame at a time, on PLAY's own sound path (play.c's Play_SoundNote, which plays a note as
// the HARP's natural bent to its pitch):
//     the tune    the HARP on SE2, a note at its frame (its start counted in half beats from the part's start, so the
//                 tune and the bass never drift apart)
//     the bass    the HARP on SE3, a root a bar, quieter until the part is known
//     the static  a note not yet learned (T-611: "a chord of all the potential notes, but where that chord is
//                 intentionally out of tune"): the true note on SE2, a little flat, and on SE1's tracks the first
//                 SONG_CHORD of the notes in the key that agree with it (sSongStatic, the least agreeing leaving first
//                 as it is learned), each out of tune the further it is from the true note -- all of it closing into
//                 tune as the note is learned, the true note last. What the follower draws still flickers among the
//                 candidates every FLICKER frames (tHeard); the sound is the chord.
// T-596, THE HUM: a daemon near its evolution hums one bar of its own part (SONG_HUM, DaemonSong_Hum), every voice of
// it at HUM_VOLUME and the map's music left as it is, so it sits under the music where a song sits over it; the note
// sounding and the pitch heard are kept in the task (tHeard), so the follower can draw what it hums as it hums it.
// It costs no RAM but the task's own data and sSongPerf (four bytes): no heap.
// T-831, SONGS OF THE MIND part B: personality writes the song once, mood performs it every time. sSongPerf is how this
// song is being performed (include/daemon_song_style.h): its tempo, volume and note length from the singer's mood, its
// voices and bass from each part's own nature. Its zeros are the song as written, exactly as before. The chord is a song of one held note a track defined
// here (PLAY's HARP from voicegroup193 and a track in ROM), so no song table row, no voicegroup and no .mid were added.
#include "global.h"
#include "daemon_song.h"
#include "m4a.h"
#include "play.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"   // T-613: ScriptContext_Enable, ALMOST's waitstate
#include "sound.h"
#include "task.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "daemons_first_seen.h"   // T-598: the SUMMONED bits
#include "event_data.h"
#include "event_scripts.h"
#include "pokedex.h"
#include "daemon_song_style.h"     // T-831: how a song is performed
#include "daemons_mind_record.h"   // T-831: the singer's mind now

extern const struct Evolution gEvolutionTable[][EVOS_PER_MON];

struct DaemonSongPart
{
    u16 note;        // its first note in sSongNotes
    u16 bass;        // its first root in sSongBass
    u16 parent;      // the form its part continues, SPECIES_NONE for a line's first
    u8 noteCount;
    u8 bassCount;
    u8 openCount;    // the opening's notes (its cry), the first it learns
    u8 bpm;
    u8 tonic;        // its key: the tonic's pitch class, and whether minor
    u8 minor;
    u8 from;         // the level its part begins
    u8 to;           // the level it is perfect at
};

// T-613: a final form's hidden CHORUS -- its runs in sSongChorusParts, one between each two verses of its song
struct DaemonSongChorus
{
    u16 species;
    u8 first;        // its first run in sSongChorusParts
    u8 count;        // its runs: the gaps between its verses
};

#include "data/daemon_songs.h"
#include "data/daemon_song_colours.h"   // T-597: which notes bring each palette slot's colour in

// T-598: an opening PLAY's freestyle listens for (DAEMONS tools/gensongs.py --write, src/data/daemon_summons.h)
struct DaemonSummon
{
    u16 species;
    u16 at;          // its first note in sSummonNotes
    u8 count;
    u8 wheel;        // the KEY WHEEL it is played on: its tonic, or a minor song's relative major's
};

#include "data/daemon_summons.h"
#include "data/daemon_song_shiny.h"   // T-602: the notes a shiny sings that its kind does not
#include "data/text/daemon_quotations.h"   // T-599's QUOTATIONS (a stub of NULLs until it lands)

#define FLICKER      4      // a static note's pitch moves every this many frames
#define PART_GAP     36     // frames between one part and the next (gensongs: 0.6 s)
#define MAX_PARTS    3
#define ALLUSION_MAX 4      // an allusion sings at most this many of a part's opening notes
#define BGM_DUCKED   85     // the map's music, under a song, as under a cry (sound.c)
// T-596: a hum's every voice at 3/8 of a song's, the map's music not ducked. A song ducks the music to a third
// (BGM_DUCKED) and sings over it; the hum is that ratio turned over -- about a third of the music's level, under it, so
// it is heard as something the daemon does beside the player and never as the game's music stopping for it. DRAFT,
// for the user's ear.
#define HUM_VOLUME   96
#define SHARE_HUM    0x100  // tShare's high byte: the song is a hum
#define SHARE_SHINY  0x200  // ...and T-602: it is sung as a shiny sings it
#define SHARE_CHORUS 0x400  // ...and T-613: its chorus sung between its verses (the last form knows its verse whole)
#define SHARE_FLAT   0x800  // ...and T-613: sung flat, as a hook played in the wrong key comes back (ALMOST)
#define BAR_HALVES   8      // a bar is four beats (gensongs: the bass's root a bar), eight half beats
// T-613: a note's length holds the rest after it too (a verse breathes at its commas and full stops); the harp sounds it
// at most this many half beats (gensongs' NOTE_RING) and is silent for the rest
#define NOTE_RING    5
#define ALMOST_FLAT  96     // T-613: how flat a hook comes back in the wrong key, of 256 to a semitone (about 40 cents)

// The task's data: the whole state of a song.
#define tPart0    0   // data[0..2]: the parts' species, oldest first
#define tParts    3
#define tPart     4   // the run playing: even, a verse (tPart / 2); odd, the chorus before the next verse (T-613)
#define tShare    5   // the last part's share; the earlier are whole
#define tLimit    6   // notes of the part to sing, 0 for all (an allusion)
#define tFrame    7   // frames since the part began
#define tNote     8   // the next note
#define tMelCum   9   // where the next note starts, in half beats
#define tBass     10
#define tBassCum  11
#define tRng      12
#define tNear     13  // the note sounding: how near it is to learned, 0..255, or -1 learned
#define tTrue     14  // its true pitch, semitones from middle C
#define tHeard    15  // T-596: the pitch heard this frame, semitones from middle C
#define NOTHING_HEARD 0x7FFF

// T-611: a static note's chord -- PLAY's HARP (voicegroup193's voice 0, as se_harp_c plays it), one held Cn3 a track,
// each track bent to its candidate. A song of one track and one of two, so a voice that has left takes no channel.
// Stopped at the note's end; left alone it ends by itself after four seconds.
extern const struct ToneData voicegroup193[];
static const u8 sChordTrack[] =
{
    0xBE, 110,        // VOL, as se_harp_c's
    0xBB, 30,         // TEMPO: 60 beats a minute
    0xBD, 0,          // VOICE 0: the HARP
    0xFF, 60, 112,    // N96 Cn3 v112: four beats, four seconds
    0xB0,             // W96
    0xB1,             // FINE
};
// a SongHeader with room for two tracks (the engine's declares one and reads on past it)
struct ChordSong
{
    u8 trackCount;
    u8 blockCount;
    u8 priority;
    u8 reverb;
    struct ToneData *tone;
    u8 *part[SONG_CHORD];
};
static const struct ChordSong sChordSongs[SONG_CHORD] =
{
    {.trackCount = 1, .priority = 3, .tone = (struct ToneData *)voicegroup193, .part = {(u8 *)sChordTrack}},
    {.trackCount = 2, .priority = 3, .tone = (struct ToneData *)voicegroup193, .part = {(u8 *)sChordTrack, (u8 *)sChordTrack}},
};

// The natural each pitch class is played from (play.c bends a sharp up from its natural), so a bend can be set
// against it without re-plucking: C C D D E F F G G A A B.
static const u8 sNaturalSemitone[12] = {0, 0, 2, 2, 4, 5, 5, 7, 7, 9, 9, 11};

static void Task_DaemonSong(u8 taskId);

// T-831: how the song playing is performed; all zeros (as it never needs setting, docs/engine.md trap 2) is as written
static struct SongPerf sSongPerf;
extern const s8 gDaemonNatures[NUM_SPECIES][5];   // src/data/daemon_natures.h (DAEMONS docs/ocean.csv)

// T-596: a voice's volume, a hum's turned down to HUM_VOLUME
static u16 Loud(s16 *data, u16 volume)
{
    volume = SongStyle_Level(volume, &sSongPerf);   // T-831: the mood's volume, never above 256
    return (data[tShare] & SHARE_HUM) ? volume * HUM_VOLUME / 256 : volume;
}

bool8 DaemonSong_Has(u16 species)
{
    return species < ARRAY_COUNT(sSongParts) && sSongParts[species].noteCount != 0;
}

bool8 DaemonSong_GrowsOn(u16 species)
{
    u32 i;

    for (i = 0; i < EVOS_PER_MON; i++)
        if (gEvolutionTable[species][i].method != 0)
            return TRUE;
    return FALSE;
}

u8 DaemonSong_ShareOf(u16 species, u32 exp)
{
    const struct DaemonSongPart *p;
    u32 lo, hi;

    if (!DaemonSong_Has(species))
        return SONG_SHARE_WHOLE;
    p = &sSongParts[species];
    lo = gExperienceTables[gSpeciesInfo[species].growthRate][p->from];
    hi = gExperienceTables[gSpeciesInfo[species].growthRate][p->to];
    if (exp >= hi)
        return SONG_SHARE_WHOLE;
    if (exp <= lo)
        return 0;
    lo = (exp - lo) * 255 / (hi - lo);
    return lo > 254 ? 254 : lo;   // perfect is every note, and the last is learned only at the level itself
}

static u8 BoxMonShare(struct BoxPokemon *box)
{
    return DaemonSong_ShareOf(GetBoxMonData(box, MON_DATA_SPECIES), GetBoxMonData(box, MON_DATA_EXP));
}

u8 DaemonSong_MonShare(struct Pokemon *mon)
{
    return BoxMonShare(&mon->box);
}

// T-602: a shiny sings as a shiny (pokemon.c's own test, which it keeps static)
static u8 BoxMonMode(struct BoxPokemon *box)
{
    u32 otId = GetBoxMonData(box, MON_DATA_OT_ID);
    u32 personality = GetBoxMonData(box, MON_DATA_PERSONALITY);

    return GET_SHINY_VALUE(otId, personality) < SHINY_ODDS ? SONG_SHINY : 0;
}

u8 DaemonSong_MonMode(struct Pokemon *mon)
{
    return BoxMonMode(&mon->box);
}

// ------------------------------------------------------------------------------------------------------- the key

static bool8 InKey(s16 midi, u8 tonic, u8 minor)
{
    u16 scale = minor ? 0x5AD : 0xAB5;   // 0 2 3 5 7 8 10 / 0 2 4 5 7 9 11
    s16 pc = (midi - tonic) % 12;

    if (pc < 0)
        pc += 12;
    return (scale >> pc) & 1;
}

// k steps along the key from a note (a note off the key steps from the key note below it), as gensongs.key_step
static s16 KeyStep(s16 midi, s8 k, u8 tonic, u8 minor)
{
    s16 n = midi;
    s8 dir = k > 0 ? 1 : -1;

    while (!InKey(n, tonic, minor))
        n--;
    for (; k != 0; k -= dir)
    {
        n += dir;
        while (!InKey(n, tonic, minor))
            n += dir;
    }
    return n;
}

static u16 NextRng(s16 *data)
{
    data[tRng] = (u16)data[tRng] * 25173 + 13849;
    return (u16)data[tRng];
}

static s32 FrameAt(const struct DaemonSongPart *p, s32 half)
{
    return SongStyle_FrameAt(half, p->bpm, &sSongPerf);   // a half beat at bpm is 30 / bpm seconds, at the mood's tempo
}

// ------------------------------------------------------------------------------------------------------ the static

// T-611: `cents` scaled by how far the note is from learned, in the pitch units of a bend (256 a semitone), as
// gensongs.engine_cents
static s16 Out(u16 cents, u8 near)
{
    return (s32)cents * 256 * (255 - near) / (100 * 255);
}

// The pitch drawn for the next FLICKER frames: true, or one of the candidates still left, as gensongs' model has it.
// Since T-611 it is only drawn (tHeard): what sounds is the chord.
static void Flicker(s16 *data, const struct DaemonSongPart *p)
{
    u8 near = data[tNear];
    u8 keep = (8 * (255 - near) + 127) / 255;
    u16 trueOdds = 64 + 191 * near / 255;
    s16 pitch = data[tTrue];

    if (keep != 0 && (NextRng(data) >> 8) >= trueOdds)
        pitch = KeyStep(data[tTrue] + 60, sSongStatic[(NextRng(data) >> 8) % keep], p->tonic, p->minor) - 60;
    data[tHeard] = pitch;   // T-596: what is drawn
}

// T-611: the candidates that sound with the true note, on SE1 -- the first SONG_CHORD still kept, a candidate k steps
// from the true note SONG_CHORD_CENTS a step out of tune (sharp above it, flat below), closing into tune as it nears
static void StartChord(s16 *data, const struct DaemonSongPart *p, u8 near)
{
    u8 keep = (8 * (255 - near) + 127) / 255, count = keep < SONG_CHORD ? keep : SONG_CHORD, i;

    m4aMPlayStop(&gMPlayInfo_SE1);
    if (count == 0)
        return;
    MPlayStart(&gMPlayInfo_SE1, (struct SongHeader *)&sChordSongs[count - 1]);
    m4aMPlayImmInit(&gMPlayInfo_SE1);
    for (i = 0; i < count; i++)
    {
        s8 k = sSongStatic[i];
        s16 bend = (KeyStep(data[tTrue] + 60, k, p->tonic, p->minor) - 60) * 256;

        bend += k > 0 ? Out(SONG_CHORD_CENTS * k, near) : -Out(SONG_CHORD_CENTS * -k, near);
        m4aMPlayPitchControl(&gMPlayInfo_SE1, 1 << i, bend);
    }
    m4aMPlayVolumeControl(&gMPlayInfo_SE1, TRACKS_ALL, Loud(data, 64 + 96 * (255 - near) / 255));
}

// ------------------------------------------------------------------------------------------------------- a part

// T-613: a final form's first chorus run, or -1 when its line has no chorus
static s16 ChorusOf(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSongChorus); i++)
    {
        if (sSongChorus[i].count != 0 && sSongChorus[i].species == species)
            return sSongChorus[i].first;
    }
    return -1;
}

static bool8 InChorus(s16 *data)
{
    return data[tPart] & 1;
}

// The form whose verse is playing (in a chorus, the verse it leads into)
static u16 VerseSpecies(s16 *data)
{
    return data[tPart0 + (data[tPart] + 1) / 2];
}

static const struct DaemonSongPart *Part(s16 *data)
{
    if (InChorus(data))
        return &sSongChorusParts[ChorusOf(data[tPart0 + data[tParts] - 1]) + data[tPart] / 2];
    return &sSongParts[data[tPart0 + data[tPart] / 2]];
}

static u8 PartShare(s16 *data)
{
    if (InChorus(data))
        return SONG_SHARE_WHOLE;
    return data[tPart] / 2 == data[tParts] - 1 ? (data[tShare] & 0xFF) : SONG_SHARE_WHOLE;
}

static u8 PartNotes(s16 *data)
{
    const struct DaemonSongPart *p = Part(data);

    return (data[tLimit] != 0 && data[tLimit] < p->noteCount) ? data[tLimit] : p->noteCount;
}

static void BeginPart(s16 *data)
{
    // T-831: each part sung with its own form's voices and bass (an evolution's earlier verses keep theirs); the mood,
    // and so the tempo, volume and length, stay the singer's. A song sung as written (sSongPerf all zeros) stays so.
    if (sSongPerf.tempo != 0)
    {
        struct SongPerf style;
        u16 species = InChorus(data) ? data[tPart0 + data[tParts] - 1] : VerseSpecies(data);

        SongStyle_Of(gDaemonNatures[species < NUM_SPECIES ? species : SPECIES_NONE], NULL, &style);
        sSongPerf.voices = style.voices;
        sSongPerf.backing = style.backing;
    }
    data[tFrame] = 0;
    data[tNote] = 0;
    data[tMelCum] = 0;
    data[tBass] = 0;
    data[tBassCum] = 0;
    data[tNear] = -1;
    data[tHeard] = NOTHING_HEARD;   // T-596
}

// T-602: what a shiny sings at a note of a form's own part -- its kind's note, unless the shiny palette moved it
static u8 ShinyNote(u16 species, u8 index, u8 note)
{
    s32 lo = 0, hi = ARRAY_COUNT(sShinyNotes);

    while (lo < hi)   // the first row of the species (the rows are sorted by species, then note)
    {
        s32 mid = (lo + hi) / 2;

        if (sShinyNotes[mid].species < species)
            lo = mid + 1;
        else
            hi = mid;
    }
    for (; lo < (s32)ARRAY_COUNT(sShinyNotes) && sShinyNotes[lo].species == species; lo++)
    {
        if (sShinyNotes[lo].index == index)
            return sShinyNotes[lo].note;
    }
    return note;
}

// T-831: three voices -- a harmony a third below a learned note (two steps down its key), on SE1, which a learned note
// leaves free (a static note's chord is SE1's, and stops this). The chord's song of one track, at 60% of the tune.
static void StartHarmony(s16 *data, const struct DaemonSongPart *p)
{
    MPlayStart(&gMPlayInfo_SE1, (struct SongHeader *)&sChordSongs[0]);
    m4aMPlayImmInit(&gMPlayInfo_SE1);
    m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, (KeyStep(data[tTrue] + 60, -2, p->tonic, p->minor) - 60) * 256
                         - ((data[tShare] & SHARE_FLAT) ? ALMOST_FLAT : 0));
    m4aMPlayVolumeControl(&gMPlayInfo_SE1, TRACKS_ALL, Loud(data, 256 * 60 / 100));
}

static void StartNote(s16 *data)
{
    const struct DaemonSongPart *p = Part(data);
    const u8 *n = sSongNotes[p->note + data[tNote]];
    u8 share = PartShare(data);
    u8 pitch = n[0];
    s32 near;

    if ((data[tShare] & SHARE_SHINY) && !InChorus(data))
        pitch = ShinyNote(VerseSpecies(data), data[tNote], pitch);
    data[tTrue] = pitch - 60;
    data[tHeard] = data[tTrue];
    Play_SoundNote(PLAY_HARP, data[tTrue], FALSE);
    if (data[tShare] & SHARE_FLAT)   // T-613: ALMOST -- the hook comes back out of tune
        m4aMPlayPitchControl(&gMPlayInfo_SE2, TRACKS_ALL,
                             (data[tTrue] - sNaturalSemitone[((data[tTrue] % 12) + 12) % 12]) * 256 - ALMOST_FLAT);
    if (share >= n[2])
    {
        data[tNear] = -1;
        m4aMPlayStop(&gMPlayInfo_SE1);
        if ((data[tShare] & SHARE_HUM) || sSongPerf.level != 0)   // T-831: or at the mood's volume
            m4aMPlayVolumeControl(&gMPlayInfo_SE2, TRACKS_ALL, Loud(data, 256));
        if (SongStyle_Harmony(&sSongPerf, TRUE))
            StartHarmony(data, p);
    }
    else
    {
        near = ((s32)share - (n[2] - SONG_WINDOW)) * 255 / SONG_WINDOW;
        if (near < 0)
            near = 0;
        if (near > 255)
            near = 255;
        data[tNear] = near;
        data[tRng] = VerseSpecies(data) * 31 + data[tNote] * 7 + 1;
        m4aMPlayVolumeControl(&gMPlayInfo_SE2, TRACKS_ALL, Loud(data, 200 + 56 * near / 255));
        // T-611: the true note a little flat, and the rest of its chord on SE1
        m4aMPlayPitchControl(&gMPlayInfo_SE2, TRACKS_ALL,
                             (data[tTrue] - sNaturalSemitone[((data[tTrue] % 12) + 12) % 12]) * 256
                             - ((data[tShare] & SHARE_FLAT) ? ALMOST_FLAT : 0) - Out(SONG_TRUE_CENTS, near));
        Flicker(data, p);
        StartChord(data, p, near);
    }
    data[tMelCum] += n[1];
    data[tNote]++;
}

static void StrikeBass(s16 *data, s16 midi)
{
    Play_SoundNote(PLAY_HARP, midi - 60, TRUE);
    m4aMPlayVolumeControl(&gMPlayInfo_SE3, TRACKS_ALL, SongStyle_Level(70 + 80 * PartShare(data) / 255, &sSongPerf));
}

// T-831: the backing between the written roots, on each beat of the root sounding (include/daemon_song_style.h's
// SongStyle_Strike): a pulse strikes the root again, broken goes root, fifth, octave, fifth, a walk steps to a key step
// below the next root. Held and drone strike nothing more: the root a bar, as written.
static void BeatBass(s16 *data, const struct DaemonSongPart *p)
{
    const u8 *b;
    u8 beats, beat;
    s32 start;

    if (data[tBass] == 0 || sSongPerf.backing == SONG_BACK_HELD || sSongPerf.backing == SONG_BACK_DRONE)
        return;
    b = sSongBass[p->bass + data[tBass] - 1];
    beats = b[1] / 2;
    start = data[tBassCum] - b[1];
    for (beat = 1; beat < beats; beat++)
    {
        if (data[tFrame] != FrameAt(p, start + 2 * beat))
            continue;
        switch (SongStyle_Strike(&sSongPerf, beat, beats, data[tBass] < p->bassCount))
        {
        case SONG_STRIKE_ROOT:
            StrikeBass(data, b[0]);
            break;
        case SONG_STRIKE_FIFTH:
            StrikeBass(data, KeyStep(b[0], 4, p->tonic, p->minor));
            break;
        case SONG_STRIKE_OCTAVE:
            StrikeBass(data, b[0] + 12);
            break;
        case SONG_STRIKE_APPROACH:
            StrikeBass(data, KeyStep(sSongBass[p->bass + data[tBass]][0], -1, p->tonic, p->minor));
            break;
        }
    }
}

static void StartBass(s16 *data)
{
    const struct DaemonSongPart *p = Part(data);
    const u8 *b = sSongBass[p->bass + data[tBass]];

    if (SongStyle_Voices(&sSongPerf) != 1)   // T-831: one voice sings alone
        StrikeBass(data, b[0]);
    data[tBassCum] += b[1];
    data[tBass]++;
}

static void EndSong(u8 taskId, bool8 cut)
{
    memset(&sSongPerf, 0, sizeof(sSongPerf));   // T-831: the next song is as written until it is told otherwise
    m4aMPlayStop(&gMPlayInfo_SE1);
    if (cut)
    {
        m4aMPlayStop(&gMPlayInfo_SE2);
        m4aMPlayStop(&gMPlayInfo_SE3);
    }
    if (!(gTasks[taskId].data[tShare] & SHARE_HUM))   // T-596: a hum never ducked it
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 256);
    DestroyTask(taskId);
}

static void Task_DaemonSong(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct DaemonSongPart *p = Part(data);
    u8 count = PartNotes(data);

    if (data[tNote] < count && data[tFrame] >= FrameAt(p, data[tMelCum]))
    {
        StartNote(data);
    }
    else if (data[tNear] >= 0)
    {
        // the note's frames are counted from its own start, so it flickers as gensongs' model does
        s32 since = data[tFrame] - FrameAt(p, data[tMelCum] - sSongNotes[p->note + data[tNote] - 1][1]);

        if (data[tNote] >= count && data[tFrame] >= FrameAt(p, data[tMelCum]))
        {
            data[tNear] = -1;                      // the part's last note is over: the chord with it
            m4aMPlayStop(&gMPlayInfo_SE1);
        }
        else if (since % FLICKER == 0)
        {
            Flicker(data, p);
        }
    }
    // T-613: a note held past NOTE_RING half beats falls silent -- the rest of its length is the breath after it
    if (data[tNote] > 0)
    {
        u8 len = sSongNotes[p->note + data[tNote] - 1][1];

        if (len > NOTE_RING && data[tFrame] == FrameAt(p, data[tMelCum] - len + NOTE_RING))
        {
            m4aMPlayStop(&gMPlayInfo_SE2);
            m4aMPlayStop(&gMPlayInfo_SE1);
            data[tNear] = -1;
        }
        // T-831: a learned note sung short (afraid, mad) stops sooner -- never later than the ring would stop it
        else if (PartShare(data) >= sSongNotes[p->note + data[tNote] - 1][2])
        {
            s32 start = FrameAt(p, data[tMelCum] - len), stop = SongStyle_StopAt(start, FrameAt(p, data[tMelCum]), &sSongPerf);

            if (stop > start && data[tFrame] == stop && (len <= NOTE_RING || stop < FrameAt(p, data[tMelCum] - len + NOTE_RING)))
            {
                m4aMPlayStop(&gMPlayInfo_SE2);
                m4aMPlayStop(&gMPlayInfo_SE1);   // and its harmony
            }
        }
    }
    if (data[tLimit] == 0)
        BeatBass(data, p);
    if (data[tLimit] == 0 && data[tBass] < p->bassCount && data[tFrame] >= FrameAt(p, data[tBassCum]))
        StartBass(data);

    if (data[tNote] >= count && data[tFrame] >= FrameAt(p, data[tMelCum]) + PART_GAP)
    {
        if (!InChorus(data) && data[tPart] / 2 >= data[tParts] - 1)
        {
            EndSong(taskId, FALSE);   // the last note rings out by itself
            return;
        }
        // the next verse, through its chorus when it is sung (T-613): runs 0, 1, 2 ... a verse even, a chorus odd
        data[tPart] += (data[tShare] & SHARE_CHORUS) ? 1 : 2;
        BeginPart(data);
        return;
    }
    data[tFrame]++;
}

// ------------------------------------------------------------------------------------------------------ the calls

bool8 DaemonSong_IsPlaying(void)
{
    return FuncIsActiveTask(Task_DaemonSong);
}

void DaemonSong_Stop(void)
{
    u8 taskId = FindTaskIdByFunc(Task_DaemonSong);

    if (taskId != TASK_NONE)
        EndSong(taskId, TRUE);
}

// T-831: how a daemon sings its song now. A held daemon (`singer`): its species' nature and its mind now. One no one holds
// (NULL): its nature alone, calm.
void DaemonSong_PerfOf(struct BoxPokemon *singer, u16 species, struct SongPerf *out)
{
    const s8 *nature = gDaemonNatures[species < NUM_SPECIES ? species : SPECIES_NONE];
    struct MindState state;

    if (singer == NULL)
    {
        SongStyle_Of(nature, NULL, out);
        return;
    }
    MindRecord_Read(singer, &state);
    SongStyle_Of(nature, &state, out);
}

bool8 DaemonSong_Start(u16 species, u8 share, u8 mode, const struct SongPerf *perf)
{
    u16 line[MAX_PARTS];
    u8 count = 0, taskId, i;
    s16 *data;

    DaemonSong_Stop();
    if (!DaemonSong_Has(species))
        return FALSE;
    if (perf != NULL)   // T-831: else as written (DaemonSong_Stop left it so)
        sSongPerf = *perf;
    line[count++] = species;
    if (!(mode & SONG_OWN_PART))
    {
        while (count < MAX_PARTS && DaemonSong_Has(sSongParts[line[count - 1]].parent))
        {
            line[count] = sSongParts[line[count - 1]].parent;
            count++;
        }
    }

    taskId = CreateTask(Task_DaemonSong, 80);
    data = gTasks[taskId].data;
    for (i = 0; i < count; i++)
        data[tPart0 + i] = line[count - 1 - i];   // oldest first
    data[tParts] = count;
    data[tPart] = 0;
    data[tShare] = share | ((mode & SONG_SHINY) ? SHARE_SHINY : 0) | ((mode & SONG_ALMOST) ? SHARE_FLAT : 0);
    // T-613: the hidden chorus, between the verses, once the last form knows its own verse whole
    if (count > 1 && share == SONG_SHARE_WHOLE && !(mode & SONG_NO_CHORUS) && ChorusOf(species) >= 0)
        data[tShare] |= SHARE_CHORUS;
    data[tLimit] = 0;
    if (mode & SONG_ALLUSION)
    {
        data[tLimit] = sSongParts[species].openCount;
        if (data[tLimit] == 0 || data[tLimit] > ALLUSION_MAX)
            data[tLimit] = ALLUSION_MAX;
    }
    if (mode & SONG_ALMOST)   // T-613: its hook alone
        data[tLimit] = sSongParts[species].openCount;
    BeginPart(data);
    m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, BGM_DUCKED);
    return TRUE;
}

// A held daemon of the species (the party first, then the boxes): its share of its own part and its mode (a shiny).
// NULL, with the share and mode untouched, when nobody holds one; else the daemon (T-831: it sings as it feels).
static struct BoxPokemon *Held(u16 species, u8 *share, u8 *mode)
{
    u32 i, j;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == species)
        {
            *share = DaemonSong_MonShare(&gPlayerParty[i]);
            *mode |= DaemonSong_MonMode(&gPlayerParty[i]);
            return &gPlayerParty[i].box;
        }
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            struct BoxPokemon *box = GetBoxedMonPtr(i, j);

            if (GetBoxMonData(box, MON_DATA_SPECIES_OR_EGG) == species)
            {
                *share = BoxMonShare(box);
                *mode |= BoxMonMode(box);
                return box;
            }
        }
    }
    return NULL;
}

// T-613 (T-610's sound): a summoned daemon sings its whole song -- every verse before its own, then its own as far as
// it knows it, its chorus between them once it knows it whole. One the player holds sings as it knows it; one nobody
// holds sings its own verse as something not yet learned (the user, 2026-11-23: "both, different songs").
bool8 DaemonSong_StartSummoned(u16 species)
{
    u8 share = 0, mode = SONG_LINE;
    struct SongPerf perf;

    DaemonSong_PerfOf(Held(species, &share, &mode), species, &perf);
    return DaemonSong_Start(species, share, mode, &perf);
}

void DaemonSong_PlayForIndex(u16 species)
{
    u32 i, j;
    u8 share = SONG_SHARE_WHOLE, mode = SONG_LINE;
    bool8 found = FALSE;
    struct BoxPokemon *singer = NULL;
    struct SongPerf perf;

    if (DaemonSong_IsPlaying())
    {
        DaemonSong_Stop();
        return;
    }
    for (i = 0; i < gPlayerPartyCount && !found; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == species)
        {
            share = DaemonSong_MonShare(&gPlayerParty[i]);
            mode |= DaemonSong_MonMode(&gPlayerParty[i]);
            singer = &gPlayerParty[i].box;
            found = TRUE;
        }
    }
    for (i = 0; i < TOTAL_BOXES_COUNT && !found; i++)
    {
        for (j = 0; j < IN_BOX_COUNT && !found; j++)
        {
            struct BoxPokemon *box = GetBoxedMonPtr(i, j);

            if (GetBoxMonData(box, MON_DATA_SPECIES_OR_EGG) == species)
            {
                share = BoxMonShare(box);
                mode |= BoxMonMode(box);
                singer = box;
                found = TRUE;
            }
        }
    }
    if (!found)
        mode |= SONG_NO_CHORUS;   // T-613: the chorus stays hidden until a daemon the player holds knows its song whole
    DaemonSong_PerfOf(singer, species, &perf);   // T-831: the first held sings as it feels; else its nature, calm
    if (!DaemonSong_Start(species, share, mode, &perf))
        PlayCry_NormalNoDucking(species, 0, CRY_VOLUME_RS, CRY_PRIORITY_NORMAL);
}

// ------------------------------------------------------------------------------------------- T-596: the wish to sing

u8 DaemonSong_Wish(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u8 share;

    if (species == SPECIES_NONE || species == SPECIES_EGG || !DaemonSong_Has(species) || !DaemonSong_GrowsOn(species))
        return 0;
    share = DaemonSong_MonShare(mon);
    if (share < SONG_WISH_FROM)
        return 0;
    return 1 + (share - SONG_WISH_FROM) * 254 / (SONG_SHARE_WHOLE - SONG_WISH_FROM);
}

// The bar it hums: the one holding the first note it has not learned (the last bar, when it has them all) -- or, one
// time in three, any bar before that, one it already sings. (A bar of under three notes takes the one before it in.)
bool8 DaemonSong_Hum(u16 species, u8 share, u16 seed, bool8 shiny, const struct SongPerf *perf)
{
    const struct DaemonSongPart *p;
    u8 i, first, end, bar, frontier;
    u16 cum, startHalf;
    s16 *data;
    u8 taskId;

    if (!DaemonSong_Has(species))
        return FALSE;
    DaemonSong_Stop();
    p = &sSongParts[species];
    frontier = 0xFF;
    for (i = 0, cum = 0; i < p->noteCount; cum += sSongNotes[p->note + i][1], i++)
    {
        if (share < sSongNotes[p->note + i][2])
        {
            frontier = cum / BAR_HALVES;
            break;
        }
        frontier = cum / BAR_HALVES;   // so far: the bar of the last note (a part learned whole hums its close)
    }
    bar = frontier;
    if (frontier > 0 && seed % 3 == 0)
        bar = (seed / 3) % frontier;
    first = end = p->noteCount;
    startHalf = 0;
    for (i = 0, cum = 0; i < p->noteCount; cum += sSongNotes[p->note + i][1], i++)
    {
        if (first == p->noteCount && cum >= bar * BAR_HALVES)
        {
            first = i;
            startHalf = cum;
        }
        if (cum >= (bar + 1) * BAR_HALVES)
        {
            end = i;
            break;
        }
    }
    if (first >= end)
        return FALSE;
    // A bar of fewer than three notes (a part's closing note can fill one alone) takes in the bar before it, so the
    // hum is always a phrase and never one held note.
    if (end - first < 3 && bar > 0)
    {
        for (i = 0, cum = 0; i < first; cum += sSongNotes[p->note + i][1], i++)
        {
            if (cum >= (bar - 1) * BAR_HALVES)
            {
                first = i;
                startHalf = cum;
                break;
            }
        }
    }

    if (perf != NULL)   // T-831: hummed as it feels
        sSongPerf = *perf;
    taskId = CreateTask(Task_DaemonSong, 80);
    data = gTasks[taskId].data;
    data[tPart0] = species;
    data[tParts] = 1;
    data[tPart] = 0;
    data[tShare] = share | SHARE_HUM | (shiny ? SHARE_SHINY : 0);
    data[tLimit] = end;     // non-zero: no bass under it
    BeginPart(data);
    data[tNote] = first;
    data[tMelCum] = startHalf;
    data[tFrame] = FrameAt(p, startHalf);
    return TRUE;
}

bool8 DaemonSong_IsHumming(void)
{
    u8 taskId = FindTaskIdByFunc(Task_DaemonSong);

    return taskId != TASK_NONE && (gTasks[taskId].data[tShare] & SHARE_HUM);
}

bool8 DaemonSong_Heard(u16 *serial, s16 *heard, s16 *truePitch, s16 *near)
{
    u8 taskId = FindTaskIdByFunc(Task_DaemonSong);
    s16 *data;

    if (taskId == TASK_NONE)
        return FALSE;
    data = gTasks[taskId].data;
    if (data[tHeard] == NOTHING_HEARD)
        return FALSE;   // between parts, or before the first note
    *serial = (data[tPart] << 8) | data[tNote];
    *heard = data[tHeard];
    *truePitch = data[tTrue];
    *near = data[tNear];
    return TRUE;
}

// T-610: what is being sung, for its words to appear with it
bool8 DaemonSong_Singing(struct DaemonSongSinging *now)
{
    u8 taskId = FindTaskIdByFunc(Task_DaemonSong);
    const struct DaemonSongPart *p;
    s16 *data;

    if (taskId == TASK_NONE)
        return FALSE;
    data = gTasks[taskId].data;
    if (data[tShare] & SHARE_HUM)
        return FALSE;
    p = Part(data);
    now->notes = &sSongNotes[p->note];
    now->noteCount = PartNotes(data);
    now->begun = data[tNote];
    now->share = PartShare(data);
    now->tonic = p->tonic;
    now->minor = p->minor;
    now->run = data[tPart];
    if (InChorus(data))
    {
        now->species = data[tPart0 + data[tParts] - 1];
        now->chorusRun = ChorusOf(now->species) + data[tPart] / 2;
    }
    else
    {
        now->species = VerseSpecies(data);
        now->chorusRun = -1;
    }
    return TRUE;
}

#if DAEMONS_DEBUG
u32 DaemonSong_ExpAtShare(u16 species, u8 share)
{
    const struct DaemonSongPart *p;
    u32 lo, hi;

    if (!DaemonSong_Has(species))
        return 0;
    p = &sSongParts[species];
    lo = gExperienceTables[gSpeciesInfo[species].growthRate][p->from];
    hi = gExperienceTables[gSpeciesInfo[species].growthRate][p->to];
    return lo + (hi - lo) * share / 255 + 1;
}
#endif

// ------------------------------------------------------------------------------------------------- T-597 its colours
// COLOUR BY SONG (the user, 2026-11-18; built 2026-11-19, approach A by the user's choice, DRAFT): a daemon's colours
// come in with the notes of its own part as it learns them. Each palette slot is tied (DAEMONS tools/gencolourbysong.py
// --write, src/data/daemon_song_colours.h) to the notes of one pitch class -- the accent nearest that note's colour on
// SYNESTHESIA's wheel -- or to the KEY, every note of the part (the body ramp, a grey accent, the streaks); a slot the
// form before already had is carried, whole from the first frame, and never greys again. A note's colour closes on it
// over the same stretch its static does, and a slot keeps SONG_COLOUR_KEEP_LOW (T-424's floor) with nothing learned.

// How much of one note's colour is in, in 256ths: none until SONG_COLOUR_WINDOW before its point, all of it at it.
static u16 NoteIn(u8 learn, u8 share)
{
    if (share >= learn)
        return 256;
    if (learn - share >= SONG_COLOUR_WINDOW)
        return 0;
    return 256 - (learn - share) * 256 / SONG_COLOUR_WINDOW;
}

void DaemonSong_ColourKeeps(u16 species, u8 share, u16 *keeps)
{
    const struct DaemonSongPart *p;
    u16 count[13];   // the pitch classes, and [12] the key: every note
    u32 sum[13];
    u32 i;

    for (i = 0; i < 16; i++)
        keeps[i] = 256;
    if (species >= ARRAY_COUNT(sSongColourTies) || !DaemonSong_Has(species))
        return;
    p = &sSongParts[species];
    for (i = 0; i < 13; i++)
    {
        count[i] = 0;
        sum[i] = 0;
    }
    for (i = 0; i < p->noteCount; i++)
    {
        const u8 *n = sSongNotes[p->note + i];
        u16 in = NoteIn(n[2], share);

        count[n[0] % 12]++;
        sum[n[0] % 12] += in;
        count[12]++;
        sum[12] += in;
    }
    for (i = 1; i < 16; i++)
    {
        u8 tie = (sSongColourTies[species][i / 2] >> ((i & 1) * 4)) & 0xF;
        u8 c;

        if (tie == 0)
            continue;
        c = tie == SONG_COLOUR_KEY ? 12 : tie - 1;
        if (count[c] == 0)
            continue;
        keeps[i] = SONG_COLOUR_KEEP_LOW + (256 - SONG_COLOUR_KEEP_LOW) * sum[c] / (256 * count[c]);
    }
}

bool8 DaemonSong_Continues(u16 earlier, u16 later)
{
    u32 i;

    for (i = 0; i < MAX_PARTS && DaemonSong_Has(later); i++)
    {
        later = sSongParts[later].parent;
        if (later == earlier)
            return TRUE;
    }
    return FALSE;
}

// --------------------------------------------------------------------------------- T-598: play its song and it comes
// The user (2026-11-18): "if you select to play your musical instrument in freestyle mode, if u select the right key and
// play a daemons song it should be recognized, I imagine it would summon that daemon -- but it shouldnt be a way to
// catch it ... he should read you a special quotation". PLAY's Listen (play.c) asks after every note, once its own
// SONGBOOK has not matched: does what was played END with a daemon's OPENING (sSummons: the first notes of its own part,
// lengthened where two would be confused), octave-blind, on its key's wheel -- a minor song on its relative major's (the
// user, 2026-11-19)? A note the wheel cannot play is SUMMON_ANY: any button stands for it. Only a daemon the INDEX has
// SEEN comes, so nothing is spoiled. It comes, sings, says its QUOTATION (none until T-599), and goes -- never caught,
// never a battle (EventScript_DaemonSummoned, daemons_follower.c's summon). DRAFT.
const u8 *DaemonSong_Listen(u8 key, const s8 *ring, u8 count)
{
    const struct DaemonSummon *s;
    const s8 *tail;
    u16 i, national;
    u8 j, tonic, want;

    for (i = 0; i < ARRAY_COUNT(sSummons); i++)
    {
        s = &sSummons[i];
        if (s->wheel != key || s->count > count)
            continue;
        tonic = sSongParts[s->species].tonic;
        tail = ring + count - s->count;
        for (j = 0; j < s->count; j++)
        {
            want = sSummonNotes[s->at + j];
            if (want != SUMMON_ANY && (tail[j] + 24) % 12 != (tonic + want) % 12)
                break;
        }
        if (j < s->count)
            continue;
        national = SpeciesToNationalPokedexNum(s->species);
        if (!GetSetPokedexFlag(national, FLAG_GET_SEEN))
            continue;   // unseen: look on -- safe even if a later table ever lets one opening end another (Musical Instruments' review)
        DaemonsSummoned_Set(national);
        gSpecialVar_0x8004 = s->species;
        return EventScript_DaemonSummoned;
    }
    // T-613: ALMOST. The user (2026-11-23): "if you play the first 7 and it matches a daemons but your key select was
    // wrong some visual effect happens like it wanted to summon something but the key was wrong (should be a similar
    // effect with the ss anne fir when u play but the key was wrong)". Every hook has a shape of its own (its buttons on
    // its wheel, tools/genverses.py), so the right buttons on another wheel still name one daemon: it does not come,
    // and its hook is heard back, flat, as the singing fir hums a song back in the wrong key.
    for (i = 0; i < ARRAY_COUNT(sSummons); i++)
    {
        s = &sSummons[i];
        if (s->wheel == key || s->count > count)
            continue;
        tonic = sSongParts[s->species].tonic;
        tail = ring + count - s->count;
        for (j = 0; j < s->count; j++)
        {
            want = sSummonNotes[s->at + j];
            if (want != SUMMON_ANY && (tail[j] + 48 - key) % 12 != (tonic + want + 12 - s->wheel) % 12)
                break;
        }
        if (j < s->count)
            continue;
        if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(s->species), FLAG_GET_SEEN))
            continue;
        gSpecialVar_0x8004 = s->species;
        return EventScript_DaemonSummonAlmost;
    }
    return NULL;
}

const u8 *DaemonSong_Quotation(u16 species)
{
    return species < ARRAY_COUNT(sDaemonQuotations) ? sDaemonQuotations[species] : NULL;
}

const u8 *DaemonSong_IndexQuotation(u16 species)
{
    if (!DaemonsSummoned_Get(SpeciesToNationalPokedexNum(species)))
        return NULL;
    return DaemonSong_Quotation(species);
}

// T-613: ALMOST's sound -- the hook of VAR_0x8004, flat, while the script waits (waitstate); then its line, the one
// PLAY says for a SONGBOOK song in the wrong key ("Close. The shape is right, and something in it sits wrong.").
static void Task_WaitSong(u8 taskId)
{
    if (!DaemonSong_IsPlaying())
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

void DaemonSong_SingAlmost(void)
{
    struct SongPerf perf;

    DaemonSong_PerfOf(NULL, gSpecialVar_0x8004, &perf);   // T-831: its nature, calm
    DaemonSong_Start(gSpecialVar_0x8004, SONG_SHARE_WHOLE, SONG_OWN_PART | SONG_ALMOST, &perf);
    CreateTask(Task_WaitSong, 80);   // a frame later at the soonest, so the script is already waiting
}
