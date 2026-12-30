#ifndef GUARD_DAEMONS_ALIGN_H
#define GUARD_DAEMONS_ALIGN_H

// T-676 (vision 10, self-alignment; 9.4's streaks): over a run, a daemon's second type leans toward its streaks.
//
// After each battle it took part in, a daemon whose known routines are mostly one type (more than half of the slots
// that hold one) that is not its second type now counts one. At ALIGN_BATTLES its second type becomes that type, and
// the count starts again: change the routines and the same count leans it again, back to the type it was born with
// too. A battle in its own second type, or with no majority, sets the count back to zero. Never said.
//
// MON_DATA_DAEMONS_ALIGN, eleven bits of its encrypted record that FRLG never awards or draws (the WINNING to WORLD
// ribbons): bits 0-5 the count, bits 6-10 the second type it has become, plus one (0: the one it was born with, so an
// old save's daemon and every trainer's are as they were). The body is the first type and never changes (9.4).
//
// Battle, the AI's type check, the SUMMARY and the field's reads (the season's party check, a follower's TOUCH) all
// read the leaned type. Only link play (union_room.c, trade.c) still reads the species' own.

#define ALIGN_BATTLES       50
#define ALIGN_COUNT_MASK    0x3F
#define ALIGN_TYPE_SHIFT    6
#define ALIGN_TYPE_MASK     0x1F

struct Pokemon;
struct BoxPokemon;

// The second type it has now: the species' own, or the one it has become.
u8 Align_Type2(struct BoxPokemon *boxMon, u16 species);
// The same for a battler, read from its party (TRANSFORM's copied species keeps that species' own).
u8 Align_BattlerType2(u8 battler);
// At a battle's end (HandleEndTurn_FinishBattle), for each daemon that took part.
void Align_OnBattleEnd(void);

#endif // GUARD_DAEMONS_ALIGN_H
