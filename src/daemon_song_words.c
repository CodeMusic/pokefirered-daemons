// T-610: A SUMMONED DAEMON'S WORDS APPEAR AS IT SINGS (the user, 2026-11-23 and 2026-11-24). DRAFT.
//
// "as it plays its song, you see the words of its quotation gradually appear as it sings ... the notes it does not
// know, the words that appear are scrambled"; "each word coloured by the notes that played as it appeared ... at
// unknown notes the superposition makes unreadable symbol-words whose colour is not fixed, cycling and blending between
// the candidate notes' colours".
//
// Each verse is set to its words a note a syllable (DAEMONS tools/genverses.py), so DAEMONS tools/gensongs.py --write
// writes each word with the note its first syllable is sung on (src/data/daemon_song_words.h). While a summoned daemon
// sings (daemons_follower.c's Task_SummonArrive), the field's text box shows them: a word is printed as its first note
// begins, on the line after the last, a new page when the box is full and with every verse and chorus.
//   its colour   the colour of its note (PLAY's own, graphics/play/key_colours.gbapal, darkened to be read on the
//                paper): the seven notes of the verse's key are put in the box's seven spare inks (4 to 10, the
//                coloured speech and THE SUBTLE LAYER's purple, none of them used while it sings) and given back after
//   learned      a word is clear once every note it is sung on is learned
//   not yet      scrambled: as many symbols as fit where the word stands, drawn again every SCRAMBLE_FRAMES in the ink of
//                a note near its own (a candidate), so its colour is never fixed
// The chorus is coloured the same way; the book shows it in italics, which the game's font has not. Nothing is saved:
// the box is cleared when the daemon has sung, and its QUOTATION (T-599) follows as before.
#include "global.h"
#include "daemon_song.h"
#include "daemon_song_words.h"
#include "malloc.h"
#include "menu.h"
#include "new_menu_helpers.h"
#include "palette.h"
#include "string_util.h"
#include "text.h"
#include "window.h"

struct DaemonSongWords
{
    const u8 *text;    // its words, one space between each
    const u8 *at;      // the note each word's first syllable is sung on
    u8 count;
};

#include "data/daemon_song_words.h"

#define WORDS_WINDOW     0      // the field's text box (new_menu_helpers.c)
#define WORDS_WIDTH      208    // its line (craft: a message box line is at most 208px)
#define WORDS_LINES      2
#define WORDS_SPACING    1      // the field's own letter spacing
#define INK_FIRST        TEXT_COLOR_RED   // 4 .. 10: the seven spare inks, a degree of the key each
#define INK_COUNT        7
#define SCRAMBLE_FRAMES  6
#define SCRAMBLED_MAX    24     // scrambled words on a page
#define WORD_MAX         40     // a word's bytes, its punctuation with it

static const u16 sKeyColours[] = INCBIN_U16("graphics/play/key_colours.gbapal");   // PLAY's, by reference: 1..12 C..B
static const u8 sMajor[INK_COUNT] = {0, 2, 4, 5, 7, 9, 11};
static const u8 sMinor[INK_COUNT] = {0, 2, 3, 5, 7, 8, 10};
static const u8 sScrambleGlyphs[] = _("&+=%<>¿¡?!/…ß");
static const u8 sSpace[] = _(" ");

struct Scrambled
{
    u8 x, y, width, degree;
};

struct WordsView
{
    const struct DaemonSongWords *words;
    u16 saved[INK_COUNT];   // the inks as they were
    u16 rng;
    s16 run;                // the part it is on (DaemonSong_Singing's run), -1 none yet
    u8 begun;               // notes of the part already begun
    u8 next;                // the next word
    const u8 *text;         // where the next word starts
    u8 x, line;
    u8 tonic, minor;
    u8 timer;
    u8 scrambledCount;
    struct Scrambled scrambled[SCRAMBLED_MAX];
};

static EWRAM_DATA struct WordsView *sView = NULL;

static u16 Rng(void)
{
    sView->rng = sView->rng * 41 + 7;
    return sView->rng;
}

static u8 Ink(u8 degree)
{
    return INK_FIRST + degree % INK_COUNT;
}

// the degree of the key a note is (an out-of-key note, the one below it)
static u8 DegreeOf(u8 midi)
{
    const u8 *scale = sView->minor ? sMinor : sMajor;
    u8 rel = (midi + 12 - sView->tonic % 12) % 12, d = INK_COUNT - 1;

    while (d > 0 && scale[d] > rel)
        d--;
    return d;
}

// the verse's key into the inks: each degree its note's colour, darkened by 3/8 to be read on the paper
static void LoadInks(void)
{
    const u8 *scale = sView->minor ? sMinor : sMajor;
    u16 pal[INK_COUNT];
    u32 i;

    for (i = 0; i < INK_COUNT; i++)
    {
        u16 c = sKeyColours[1 + (sView->tonic + scale[i]) % 12];
        u16 r = (c & 0x1F) * 5 / 8, g = ((c >> 5) & 0x1F) * 5 / 8, b = ((c >> 10) & 0x1F) * 5 / 8;

        pal[i] = r | (g << 5) | (b << 10);
    }
    LoadPalette(pal, BG_PLTT_ID(GetWindowAttribute(WORDS_WINDOW, WINDOW_PALETTE_NUM)) + INK_FIRST, PLTT_SIZEOF(INK_COUNT));
}

static void Print(const u8 *str, u8 x, u8 line, u8 ink)
{
    u8 colours[3] = {TEXT_COLOR_WHITE, ink, TEXT_COLOR_LIGHT_GRAY};

    AddTextPrinterParameterized4(WORDS_WINDOW, FONT_NORMAL, x, 1 + line * 16, WORDS_SPACING, 0, colours, TEXT_SKIP_DRAW, str);
}

// symbols, as many as fit in the word's width, in the ink of a note near its own
static void DrawScrambled(struct Scrambled *s)
{
    static const s8 sNear[] = {0, 1, -1, 2, -2};
    u8 buf[WORD_MAX + 1], glyph[2];
    u32 n = 0;

    glyph[1] = EOS;
    buf[0] = EOS;
    while (n < WORD_MAX)
    {
        glyph[0] = sScrambleGlyphs[Rng() % (ARRAY_COUNT(sScrambleGlyphs) - 1)];
        buf[n] = glyph[0];
        buf[n + 1] = EOS;
        if (GetStringWidth(FONT_NORMAL, buf, WORDS_SPACING) > s->width)
        {
            buf[n] = EOS;
            break;
        }
        n++;
    }
    FillWindowPixelRect(WORDS_WINDOW, PIXEL_FILL(TEXT_COLOR_WHITE), s->x, s->y * 16, s->width + 1, 16);
    Print(buf, s->x, s->y, Ink(s->degree + INK_COUNT + sNear[Rng() % ARRAY_COUNT(sNear)]));
}

static void NewPage(void)
{
    FillWindowPixelBuffer(WORDS_WINDOW, PIXEL_FILL(TEXT_COLOR_WHITE));
    sView->x = 0;
    sView->line = 0;
    sView->scrambledCount = 0;
}

// the next word, sung from its first note: clear when every note it is sung on is learned
static void PrintWord(const struct DaemonSongSinging *now)
{
    const struct DaemonSongWords *w = sView->words;
    u8 buf[WORD_MAX + 1];
    u8 first = w->at[sView->next], last, n = 0, i, learned = TRUE, width;
    u16 space;

    while (*sView->text == CHAR_SPACE)
        sView->text++;
    while (*sView->text != EOS && *sView->text != CHAR_SPACE && n < WORD_MAX)
        buf[n++] = *sView->text++;
    buf[n] = EOS;
    last = sView->next + 1 < w->count ? w->at[sView->next + 1] - 1 : now->noteCount - 1;
    for (i = first; i <= last && i < now->noteCount; i++)
    {
        if (now->share < now->notes[i][2])
            learned = FALSE;
    }
    sView->next++;

    width = GetStringWidth(FONT_NORMAL, buf, WORDS_SPACING);
    space = sView->x == 0 ? 0 : GetStringWidth(FONT_NORMAL, sSpace, WORDS_SPACING) + WORDS_SPACING;
    if (sView->x + space + width > WORDS_WIDTH)
    {
        if (sView->line + 1 >= WORDS_LINES)
            NewPage();
        else
            sView->line++;
        sView->x = 0;
        space = 0;
    }
    sView->x += space;
    if (learned)
    {
        Print(buf, sView->x, sView->line, Ink(DegreeOf(now->notes[first][0])));
    }
    else if (sView->scrambledCount < SCRAMBLED_MAX)
    {
        struct Scrambled *s = &sView->scrambled[sView->scrambledCount++];

        s->x = sView->x;
        s->y = sView->line;
        s->width = width;
        s->degree = DegreeOf(now->notes[first][0]);
        DrawScrambled(s);
    }
    sView->x += width;
}

bool8 DaemonSongWords_Open(void)
{
    u32 i;
    u16 *pal;

    if (sView != NULL)
        DaemonSongWords_Close();
    sView = AllocZeroed(sizeof(*sView));
    if (sView == NULL)
        return FALSE;
    pal = &gPlttBufferUnfaded[BG_PLTT_ID(GetWindowAttribute(WORDS_WINDOW, WINDOW_PALETTE_NUM)) + INK_FIRST];
    for (i = 0; i < INK_COUNT; i++)
        sView->saved[i] = pal[i];
    sView->run = -1;
    sView->rng = 1;
    DrawDialogueFrame(WORDS_WINDOW, TRUE);
    return TRUE;
}

void DaemonSongWords_Update(void)
{
    struct DaemonSongSinging now;
    bool8 drawn = FALSE;
    u32 i;

    if (sView == NULL || !DaemonSong_Singing(&now))
        return;
    if (now.run != sView->run)   // a new verse, or the chorus: a new page, its own key and its own words
    {
        sView->run = now.run;
        sView->begun = 0;
        sView->next = 0;
        sView->words = NULL;
        if (now.chorusRun >= 0 && now.chorusRun < (s16)ARRAY_COUNT(sSongChorusWords))
            sView->words = &sSongChorusWords[now.chorusRun];
        else if (now.chorusRun < 0 && now.species < ARRAY_COUNT(sSongWords))
            sView->words = &sSongWords[now.species];
        if (sView->words != NULL && sView->words->text == NULL)
            sView->words = NULL;
        sView->text = sView->words != NULL ? sView->words->text : NULL;
        sView->tonic = now.tonic;
        sView->minor = now.minor;
        sView->rng = now.species * 31 + now.run + 1;
        LoadInks();
        NewPage();
        drawn = TRUE;
    }
    for (; sView->begun < now.begun; sView->begun++)
    {
        while (sView->words != NULL && sView->next < sView->words->count && sView->words->at[sView->next] == sView->begun)
        {
            PrintWord(&now);
            drawn = TRUE;
        }
    }
    if (++sView->timer >= SCRAMBLE_FRAMES && sView->scrambledCount != 0)
    {
        sView->timer = 0;
        for (i = 0; i < sView->scrambledCount; i++)
            DrawScrambled(&sView->scrambled[i]);
        drawn = TRUE;
    }
    if (drawn)
        CopyWindowToVram(WORDS_WINDOW, COPYWIN_GFX);
}

bool8 DaemonSongWords_Shown(void)
{
    return sView != NULL && sView->run >= 0;
}

void DaemonSongWords_Close(void)
{
    if (sView == NULL)
        return;
    LoadPalette(sView->saved, BG_PLTT_ID(GetWindowAttribute(WORDS_WINDOW, WINDOW_PALETTE_NUM)) + INK_FIRST,
                PLTT_SIZEOF(INK_COUNT));
    ClearDialogWindowAndFrame(WORDS_WINDOW, TRUE);
    FREE_AND_SET_NULL(sView);
}
