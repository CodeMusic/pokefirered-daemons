#ifndef GUARD_DAEMONS_PROFILE_H
#define GUARD_DAEMONS_PROFILE_H

// T-816 (the user, 2026-12-07): THE PROFILE. From the start the game counts which TYPES of routine the player uses
// (gSaveBlock2Ptr->routineRecord, never shown). On CORPUS's tenth floor one of its staff battles from that file: each
// turn the routine it favours among the active daemon's own is bet on, and if it is used it does not land.
//
// - The bet is always on: what is learned in one turn holds in the next. The file is not written to during the battle.
// - The bet is a routine, not a type: of two FLOW routines only the favoured one is stopped.
// - Nothing is bet on a daemon whose only other routines could not hurt anyone, so nobody is stuck. The three daemons
//   of this trainer have no type they are immune to, which that rule leans on: keep it so.
// - A thin file (an old save's, or a run that hardly battled) falls back to the obvious: its own type, then its power.

#define ROUTINE_RECORD_SIZE  20   // one a type (NUMBER_OF_MON_TYPES is 18), and two spare
#define ROUTINE_RECORD_THIN  20   // fewer uses than this and the file is not read

// Cmd_attackcanceler, once the routine is certain to be used. Writes it down, or, in this trainer's battle, answers
// TRUE when it was the one bet on.
bool8 Profile_RoutineUsed(void);

#if DAEMONS_DEBUG
void Profile_DebugFavourLead(void);
#endif

#endif // GUARD_DAEMONS_PROFILE_H
