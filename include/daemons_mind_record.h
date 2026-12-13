#ifndef GUARD_DAEMONS_MIND_RECORD_H
#define GUARD_DAEMONS_MIND_RECORD_H

#include "daemons_mind.h"

// T-849: a daemon's mind where the game keeps it -- inside its own encrypted record, 0 B of new save (include/
// daemons_mind.h has the layout's source, the companion's pack.ts): the six contest bytes (FEEBAS's bit kept), the
// substruct's filler bits 1-15 (the GIFT's bit 0 kept, MON_DATA_DAEMONS_MIND), the five contest ribbon ranks, and
// unusedRibbons bits 0 (INIT: the mind is the game's) and 1 (the clock that stamped it). A daemon from before has its
// four old values carried across once, on its first load. Nothing is resident but the small pushes' carry (48 B).

struct BoxPokemon;

// The mind now. Every load settles it to the game's clock (Feelings_Now); a daemon never stamped is at its nature.
void MindRecord_Load(struct BoxPokemon *boxMon, struct Mind *mind, s32 *now);
// Kept, at `now` (the load's): packed, stamped, INIT and the clock set.
void MindRecord_Store(struct BoxPokemon *boxMon, const struct Mind *mind, s32 now);
// What every reader of the game reads: State, now.
void MindRecord_Read(struct BoxPokemon *boxMon, struct MindState *out);
// How long ago it was last stamped, in ticks; 0xFFFF when never, or by the other clock (long gone).
u16 MindRecord_TicksSince(struct BoxPokemon *boxMon);

// A push: one of the game's moments (MIND_KIND_*, the shared PUSHES table), or shifts of its own in tenths of a point
// (an item's row). Skipped for an empty slot, an egg or an AWAY daemon.
void Mind_PushKind(struct BoxPokemon *boxMon, u8 kind);
void Mind_PushTenths(struct BoxPokemon *boxMon, const s8 *tenths, u16 flags);

#if DAEMONS_DEBUG
void MindRecord_DebugAge(struct BoxPokemon *boxMon, u16 ticks);   // its stamp made older
#endif

#endif // GUARD_DAEMONS_MIND_RECORD_H
