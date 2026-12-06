#include "global.h"
#include "event_data.h"
#include "string_util.h"
#include "characters.h"
#include "save.h"
#include "gba/flash_internal.h"
#include "constants/flags.h"

//  T-630, T-628: THE WIRE between plays -- THE MAILBOX, and the telephone that reads it (docs/wire-spike.md 3; the user,
//  2026-11-30, by multiple choice: a telephone at home, pick up to receive, call out to send).
//
//  The companion's nights reach a cartridge through the save file it already syncs, so this half needs no host at all.
//  They ride two flash sectors no save touches: 30 and 31, which held the e-Reader's Trainer Tower (DAEMONS has no
//  e-Reader; ReadTrainerTowerAndValidate already answers FALSE, so the tower uses the ROM's own floors either way, and
//  CEReaderTool_SaveTrainerTower now refuses to write them). Both are read and written whole, through gSaveDataBuffer,
//  which already exists: no new RAM. FORMAT 1, little-endian, after the u32 sentinel the e-Reader used:
//
//  SECTOR 30, THE INBOX (the companion writes, the game reads)
//    header 16: u16 format (1), u16 batch (the companion's count), u32 writtenDay, u16 count, u16 bodyLength,
//               u32 checksum: the sum of the body's u32 words, the last one zero-padded
//    entries:   u8 kind (1 LINE, 2 RUMOUR, 3 PAGE, 4 GIFT), u8 nightsAgo, u16 who, u8 localId, u8 length, then
//               `length` bytes of words in the game's own charmap, already wrapped by the companion's checker (\n, \p,
//               EOS last). A GIFT carries nothing the telephone can say yet and is passed over.
//  SECTOR 31, THE OUTBOX (the game writes, the companion reads)
//    header 12: u16 format (1), u16 batchRead (THE ACK: the inbox batch the player has heard), u32 playedMinutes,
//               u16 count (events ever written), u16 checksum: the events' u32 sum, folded as save.c folds its own
//    events:    8 each, a ring of WIRE_OUTBOX_RING: u8 kind, u8 arg, u16 mapId, u32 playedMinutes -- only what the
//               save does not already say (the companion diffs two SYNCs for the rest)
//
//  A bad inbox cannot hurt the game: it is not in a save slot, and a checksum that fails is a quiet line. Every word
//  the telephone says came through the hub's checker first; a control code the game would act on (a sound, a colour,
//  a placeholder) refuses the whole entry here too.

#define WIRE_MAIL_FORMAT        1
#define WIRE_MAIL_BODY_OFFSET   4                                   // after the sentinel
#define WIRE_MAIL_SPACE         (SECTOR_DATA_SIZE - WIRE_MAIL_BODY_OFFSET)
#define WIRE_INBOX_HEADER       16
#define WIRE_INBOX_ENTRY_HEAD   6
#define WIRE_OUTBOX_HEADER      12
#define WIRE_OUTBOX_EVENT       8
#define WIRE_OUTBOX_RING        ((WIRE_MAIL_SPACE - WIRE_OUTBOX_HEADER) / WIRE_OUTBOX_EVENT)

enum { WIRE_KIND_LINE = 1, WIRE_KIND_RUMOUR, WIRE_KIND_PAGE, WIRE_KIND_GIFT };
enum { WIRE_EVENT_LISTENED = 1, WIRE_EVENT_CALLED_OUT };
enum { WIRE_LINE_QUIET, WIRE_LINE_NOTHING_NEW, WIRE_LINE_NEW };

static const u8 sText_FromLastNight[] = _("From last night:");     // DRAFT
static const u8 sText_From[] = _("From ");                         // DRAFT
static const u8 sText_NightsAgo[] = _(" nights ago:");             // DRAFT

static u8 *Body(void)
{
    return gSaveDataBuffer.data + WIRE_MAIL_BODY_OFFSET;
}

static u16 Get16(const u8 *p) { return p[0] | (p[1] << 8); }
static u32 Get32(const u8 *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((u32)p[3] << 24); }
static void Put16(u8 *p, u16 v) { p[0] = v; p[1] = v >> 8; }
static void Put32(u8 *p, u32 v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }

static u32 Sum(const u8 *p, u32 length)
{
    u32 sum = 0, i;
    for (i = 0; i < length; i += 4)
    {
        u32 word = 0, k;
        for (k = 0; k < 4 && i + k < length; k++)
            word |= (u32)p[i + k] << (8 * k);
        sum += word;
    }
    return sum;
}

static bool8 ReadMailSector(u8 sector)
{
    ReadFlash(sector, 0, &gSaveDataBuffer, SECTOR_SIZE);
    return *(u32 *)gSaveDataBuffer.data == SPECIAL_SECTOR_SENTINEL;
}

//  the inbox, read and checked into gSaveDataBuffer; FALSE for an empty, foreign or broken one
static bool8 ReadInbox(void)
{
    const u8 *b;
    u16 bodyLength;
    if (!ReadMailSector(SECTOR_ID_TRAINER_TOWER_1))
        return FALSE;
    b = Body();
    bodyLength = Get16(b + 10);
    if (Get16(b) != WIRE_MAIL_FORMAT || bodyLength > WIRE_MAIL_SPACE - WIRE_INBOX_HEADER)
        return FALSE;
    return Sum(b + WIRE_INBOX_HEADER, bodyLength) == Get32(b + 12);
}

//  can the telephone say this? its words end in EOS and hold no control code but a new line or a new box
static bool8 Sayable(const u8 *entry, const u8 *end)
{
    u8 kind = entry[0], length = entry[5], i;
    const u8 *words = entry + WIRE_INBOX_ENTRY_HEAD;
    if (kind < WIRE_KIND_LINE || kind > WIRE_KIND_PAGE || length == 0 || words + length > end || words[length - 1] != EOS)
        return FALSE;
    for (i = 0; i < length - 1; i++)
        if (words[i] >= CHAR_DYNAMIC && words[i] != CHAR_PROMPT_SCROLL && words[i] != CHAR_PROMPT_CLEAR && words[i] != CHAR_NEWLINE)
            return FALSE;
    return TRUE;
}

//  the n-th entry the telephone can say, or NULL; the inbox must already be in gSaveDataBuffer
static const u8 *SayableEntry(u16 n, u16 *sayable)
{
    const u8 *b = Body(), *entry = b + WIRE_INBOX_HEADER, *end = entry + Get16(b + 10), *found = NULL;
    u16 count = Get16(b + 8), i, seen = 0;
    for (i = 0; i < count && entry + WIRE_INBOX_ENTRY_HEAD <= end; i++)
    {
        if (Sayable(entry, end))
        {
            if (seen == n && found == NULL)
                found = entry;
            seen++;
        }
        entry += WIRE_INBOX_ENTRY_HEAD + entry[5];
    }
    if (sayable != NULL)
        *sayable = seen;
    return found;
}

static u32 PlayedMinutes(void)
{
    return gSaveBlock2Ptr->playTimeHours * 60 + gSaveBlock2Ptr->playTimeMinutes;
}

//  the outbox, read into gSaveDataBuffer, or begun afresh when there is none or it is broken
static void ReadOutbox(void)
{
    u8 *b;
    bool8 ok = ReadMailSector(SECTOR_ID_TRAINER_TOWER_2);
    b = Body();
    if (ok && Get16(b) == WIRE_MAIL_FORMAT)
    {
        u16 kept = min(Get16(b + 8), WIRE_OUTBOX_RING);
        u32 sum = Sum(b + WIRE_OUTBOX_HEADER, kept * WIRE_OUTBOX_EVENT);
        if ((u16)(sum + (sum >> 16)) == Get16(b + 10))
            return;
    }
    CpuFill32(0, &gSaveDataBuffer, sizeof(gSaveDataBuffer));
    *(u32 *)gSaveDataBuffer.data = SPECIAL_SECTOR_SENTINEL;
    Put16(b, WIRE_MAIL_FORMAT);
}

static void WriteOutboxEvent(u8 kind, u8 arg)
{
    u8 *b = Body(), *event;
    u16 count = Get16(b + 8);
    u32 sum;
    event = b + WIRE_OUTBOX_HEADER + (count % WIRE_OUTBOX_RING) * WIRE_OUTBOX_EVENT;
    event[0] = kind;
    event[1] = arg;
    Put16(event + 2, (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum);
    Put32(event + 4, PlayedMinutes());
    if (count < 0xFFFF)
        count++;
    Put16(b + 8, count);
    Put32(b + 4, PlayedMinutes());
    sum = Sum(b + WIRE_OUTBOX_HEADER, min(count, WIRE_OUTBOX_RING) * WIRE_OUTBOX_EVENT);
    Put16(b + 10, sum + (sum >> 16));
    ProgramFlashSectorAndVerify(SECTOR_ID_TRAINER_TOWER_2, (u8 *)&gSaveDataBuffer);
}

//  special: the telephone is picked up. VAR_RESULT: WIRE_LINE_QUIET (no inbox, or a broken one), _NOTHING_NEW (every
//  batch already heard), _NEW; VAR_0x8004 the messages it can say, and gStringVar1 that number.
void WireMailbox_Open(void)
{
    u16 batch, sayable = 0;
    gSpecialVar_Result = WIRE_LINE_QUIET;
    gSpecialVar_0x8004 = 0;
    if (!ReadInbox())
        return;
    batch = Get16(Body() + 2);
    SayableEntry(0, &sayable);
    if (sayable == 0)
        return;
    ReadOutbox();
    if (Get16(Body() + 2) == batch)
    {
        gSpecialVar_Result = WIRE_LINE_NOTHING_NEW;
        return;
    }
    gSpecialVar_Result = WIRE_LINE_NEW;
    gSpecialVar_0x8004 = sayable;
    ConvertIntToDecimalStringN(gStringVar1, sayable, STR_CONV_MODE_LEFT_ALIGN, 3);
}

//  special: message VAR_0x8005 into gStringVar4 -- when it came, a new box, then its words. VAR_RESULT FALSE past the last.
void WireMailbox_Play(void)
{
    const u8 *entry;
    u8 *s = gStringVar4;
    gSpecialVar_Result = FALSE;
    if (!ReadInbox() || (entry = SayableEntry(gSpecialVar_0x8005, NULL)) == NULL)
        return;
    if (entry[1] <= 1)
        s = StringCopy(s, sText_FromLastNight);
    else
    {
        s = StringCopy(s, sText_From);
        s = ConvertIntToDecimalStringN(s, entry[1], STR_CONV_MODE_LEFT_ALIGN, 3);
        s = StringCopy(s, sText_NightsAgo);
    }
    *s++ = CHAR_PROMPT_CLEAR;
    memcpy(s, entry + WIRE_INBOX_ENTRY_HEAD, entry[5]);
    gSpecialVar_Result = TRUE;
}

//  special: every message heard -- THE ACK into the outbox, so the companion's next SYNC drops the batch from its queue
void WireMailbox_Ack(void)
{
    u16 batch, sayable = 0;
    if (!ReadInbox())
        return;
    batch = Get16(Body() + 2);
    SayableEntry(0, &sayable);
    ReadOutbox();
    Put16(Body() + 2, batch);
    WriteOutboxEvent(WIRE_EVENT_LISTENED, min(sayable, 0xFF));
}

//  special: the player calls out down the line; the companion's next SYNC sees it (and FLAG_WIRE_CALLING, which the
//  script sets) and opens SEND / RECEIVE, as AWAY's ASKED does (T-358)
void WireMailbox_CallOut(void)
{
    ReadOutbox();
    WriteOutboxEvent(WIRE_EVENT_CALLED_OUT, 0);
}
