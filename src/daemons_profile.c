#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "pokemon.h"
#include "util.h"
#include "daemons_profile.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/moves.h"
#include "constants/opponents.h"

// T-816: include/daemons_profile.h.

STATIC_ASSERT(NUMBER_OF_MON_TYPES <= ROUTINE_RECORD_SIZE, RoutineRecordHoldsEveryType);

#define NO_BATTLES_OF_THE_PLAYERS (BATTLE_TYPE_LINK | BATTLE_TYPE_SAFARI | BATTLE_TYPE_OLD_MAN_TUTORIAL | BATTLE_TYPE_POKEDUDE)

static bool8 IsProfileBattle(void)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        && !(gBattleTypeFlags & (BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_TRAINER_TOWER))
        && gTrainerBattleOpponent_A == TRAINER_CORPUS_PROFILE;
}

static void Record(u8 type)
{
    u8 *record = gSaveBlock2Ptr->routineRecord;
    u8 i;

    if (type >= NUMBER_OF_MON_TYPES)
        return;
    // Full: every count halves, so the order stays and what is done lately weighs more than what was done once.
    if (record[type] == 255)
        for (i = 0; i < NUMBER_OF_MON_TYPES; i++)
            record[i] /= 2;
    record[type]++;
}

// Whether a routine could hurt the trainer's daemon on any turn. A power of 1 only answers or only sometimes hurts, and
// these wait on a condition: the foe asleep, its own user asleep, something stored up, its first turn.
static bool8 IsAWayOut(u16 move)
{
    if (gBattleMoves[move].power <= 1)
        return FALSE;
    switch (gBattleMoves[move].effect)
    {
    case EFFECT_DREAM_EATER:
    case EFFECT_SNORE:
    case EFFECT_SPIT_UP:
    case EFFECT_FAKE_OUT:
        return FALSE;
    }
    return TRUE;
}

// The slot the file favours among the battler's four, or MAX_MON_MOVES for no bet.
static u8 Bet(u8 battler)
{
    const u8 *record = gSaveBlock2Ptr->routineRecord;
    struct BattlePokemon *mon = &gBattleMons[battler];
    u8 unusable = CheckMoveLimitations(battler, 0, MOVE_LIMITATIONS_ALL);
    u8 i, best = MAX_MON_MOVES;
    u16 uses = 0;
    s32 bestScore = -1;

    for (i = 0; i < NUMBER_OF_MON_TYPES; i++)
        uses += record[i];
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        const struct BattleMove *move = &gBattleMoves[mon->moves[i]];
        s32 score;

        if (unusable & gBitTable[i])
            continue;
        score = move->power;
        if (move->power != 0 && (move->type == mon->type1 || move->type == mon->type2))
            score += 0x100;
        if (uses >= ROUTINE_RECORD_THIN && move->type < NUMBER_OF_MON_TYPES)
            score += record[move->type] * 0x200;
        if (score > bestScore)
        {
            bestScore = score;
            best = i;
        }
    }
    if (best == MAX_MON_MOVES || !IsAWayOut(mon->moves[best]))   // stopping it takes no way out
        return best;
    for (i = 0; i < MAX_MON_MOVES; i++)
        if (i != best && !(unusable & gBitTable[i]) && IsAWayOut(mon->moves[i]))
            return best;
    return MAX_MON_MOVES;
}

bool8 Profile_RoutineUsed(void)
{
    struct BattlePokemon *mon = &gBattleMons[gBattlerAttacker];

    if (GetBattlerSide(gBattlerAttacker) != B_SIDE_PLAYER || (gBattleTypeFlags & NO_BATTLES_OF_THE_PLAYERS))
        return FALSE;
    // The player's own choice only: not the later turns of one, not a routine another routine called, not STRUGGLE.
    if ((mon->status2 & STATUS2_MULTIPLETURNS) || gCurrMovePos >= MAX_MON_MOVES || gCurrentMove != mon->moves[gCurrMovePos])
        return FALSE;
    if (IsProfileBattle())
        return Bet(gBattlerAttacker) == gCurrMovePos;
    Record(gBattleMoves[gCurrentMove].type);
    return FALSE;
}

#if DAEMONS_DEBUG
// DEBUG -> GAME EVENTS -> THE PROFILE: a file full of the type of slot 1's first routine.
void Profile_DebugFavourLead(void)
{
    u16 move = GetMonData(&gPlayerParty[0], MON_DATA_MOVE1, NULL);
    u8 i;

    for (i = 0; i < ROUTINE_RECORD_SIZE; i++)
        gSaveBlock2Ptr->routineRecord[i] = 0;
    if (move != MOVE_NONE && move < MOVES_COUNT && gBattleMoves[move].type < NUMBER_OF_MON_TYPES)
        gSaveBlock2Ptr->routineRecord[gBattleMoves[move].type] = 100;
}
#endif
