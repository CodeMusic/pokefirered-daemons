#ifndef GUARD_DAEMONS_WIRE_H
#define GUARD_DAEMONS_WIRE_H

//  T-621: THE WIRE. docs/wire-spike.md.

#include "save.h"

#define WIRE_HOST_MAGIC 0x45524957  // "WIRE": written every frame by a host that is listening

enum {
    WIRE_IDLE,
    WIRE_ASKED,      // the game asked; the host is writing
    WIRE_ANSWERED,   // the host wrote the line into gStringVar4
    WIRE_FAILED,     // the host could not; the written line is said
};

struct DaemonsWire
{
    u32 host;        // WIRE_HOST_MAGIC while a host is there; the game clears it to see it come back
    u8 state;
    u8 speaker;      // the local id of who was talked to
    u8 mapGroup;
    u8 mapNum;
    u16 seq;         // which ask this is
    u16 waited;      // frames the last ask waited
};

//  T-631: in every build, and costing no new RAM. The handshake lives in the 116 unused bytes of gSaveDataBuffer's
//  footer (struct SaveSector .unused): nothing reads them back -- a save zeroes the whole buffer first and writes the
//  footer's unused bytes to flash only as padding, and THE MAILBOX (sectors 30-31) never looks past its data. A host
//  finds it at gSaveDataBuffer + offsetof(struct SaveSector, unused) (tools/wire_bridge.py reads both out of the .elf).
//  A load can leave an old heartbeat there, read back from a save made while a host was listening; the game clears
//  .host at every ask and waits for it to come back, so a stale one costs one short wait, once.
#define gDaemonsWire (*(struct DaemonsWire *)gSaveDataBuffer.unused)
STATIC_ASSERT(sizeof(struct DaemonsWire) <= sizeof(((struct SaveSector *)0)->unused), DaemonsWireFitsTheFooter);

void DaemonsWire_Ask(void);   // special (waitstate): VAR_RESULT TRUE when a line was written into gStringVar4

#endif // GUARD_DAEMONS_WIRE_H
