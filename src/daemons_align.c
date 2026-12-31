#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "pokemon.h"
#include "daemons_align.h"
#include "constants/battle.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/species.h"

// T-676: include/daemons_align.h.

static u16 Read(struct BoxPokemon *boxMon)
{
    return GetBoxMonData(boxMon, MON_DATA_DAEMONS_ALIGN, NULL);
}

static void Write(struct BoxPokemon *boxMon, u8 count, u8 typePlusOne)
{
    u16 align = (count & ALIGN_COUNT_MASK) | ((typePlusOne & ALIGN_TYPE_MASK) << ALIGN_TYPE_SHIFT);

    SetBoxMonData(boxMon, MON_DATA_DAEMONS_ALIGN, &align);
}

u8 Align_Type2(struct BoxPokemon *boxMon, u16 species)
{
    u8 become;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return TYPE_NORMAL;
    become = (Read(boxMon) >> ALIGN_TYPE_SHIFT) & ALIGN_TYPE_MASK;
    if (become == 0 || become > NUMBER_OF_MON_TYPES)
        return gSpeciesInfo[species].types[1];
    return become - 1;
}

u8 Align_BattlerType2(u8 battler)
{
    struct Pokemon *party = GetBattlerSide(battler) == B_SIDE_PLAYER ? gPlayerParty : gEnemyParty;
    struct Pokemon *mon = &party[gBattlerPartyIndexes[battler]];
    u16 species = gBattleMons[battler].species;

    if (GetMonData(mon, MON_DATA_SPECIES, NULL) != species)
        return gSpeciesInfo[species].types[1];
    return Align_Type2(&mon->box, species);
}

// The type more than half of its filled slots carry, or TYPE_NONE: the streaks it shows (9.4), an empty slot none.
static u8 MajorityType(struct BoxPokemon *boxMon)
{
    u8 counts[NUMBER_OF_MON_TYPES] = {0};
    u8 i, known = 0, best = TYPE_NONE;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = GetBoxMonData(boxMon, MON_DATA_MOVE1 + i, NULL);
        u8 type;

        if (move == MOVE_NONE || move >= MOVES_COUNT)
            continue;
        type = gBattleMoves[move].type;
        if (type >= NUMBER_OF_MON_TYPES)
            continue;
        known++;
        counts[type]++;
    }
    for (i = 0; i < NUMBER_OF_MON_TYPES; i++)
        if (counts[i] * 2 > known)
            best = i;
    return best;
}

static void OneBattle(struct BoxPokemon *boxMon)
{
    u16 species = GetBoxMonData(boxMon, MON_DATA_SPECIES, NULL);
    u16 align;
    u8 count, become, type2, toward;

    if (species == SPECIES_NONE || species >= NUM_SPECIES || boxMon->isEgg || boxMon->away)
        return;
    align = Read(boxMon);
    count = align & ALIGN_COUNT_MASK;
    become = (align >> ALIGN_TYPE_SHIFT) & ALIGN_TYPE_MASK;
    type2 = Align_Type2(boxMon, species);
    toward = MajorityType(boxMon);
    if (toward == TYPE_NONE || toward == type2)
    {
        if (count != 0)
            Write(boxMon, 0, become);
        return;
    }
    if (++count < ALIGN_BATTLES)
    {
        Write(boxMon, count, become);
        return;
    }
    // Leaned: the type it was born with is kept as 0, so it reads the species' own again after an evolution.
    Write(boxMon, 0, toward == gSpeciesInfo[species].types[1] ? 0 : toward + 1);
}

void Align_OnBattleEnd(void)
{
    u8 i, tookPart;

    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_OLD_MAN_TUTORIAL | BATTLE_TYPE_POKEDUDE | BATTLE_TYPE_SAFARI))
        return;
    tookPart = gBattleStruct->feelingsTookPart;
    for (i = 0; i < gBattlersCount; i++)
        if (GetBattlerSide(i) == B_SIDE_PLAYER)
            tookPart |= 1 << gBattlerPartyIndexes[i];
    for (i = 0; i < PARTY_SIZE; i++)
        if (tookPart & (1 << i))
            OneBattle(&gPlayerParty[i].box);
}

