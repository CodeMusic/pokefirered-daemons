#include "global.h"
#include "event_data.h"
#include "link.h"
#include "main.h"
#include "palette.h"
#include "constants/flags.h"
#include "constants/global.h"
#include "daemons_join.h"

//  T-712: THE EDITIONS' COLOUR AT THE JOIN (the user, 2026-12-06: "GBA only, a colour of its own, once, at the first trade
//  or link"). CONTENT is FireRed's and CONTEXT LeafGreen's, and red and green light make yellow: a colour neither
//  cartridge has alone, which no eye can tell from the real one. Where vanilla shows white as the two sides meet -- the
//  crossing of a link trade, the VS of a link battle -- the first meeting of the two editions shows it instead. Nothing
//  says why (craft rule 1). Each cartridge keeps its own flag, and nothing here is sent over the link. DRAFT.

#define RGB_JOIN RGB(31, 31, 0)

static bool8 EditionsMeet(u8 players)
{
    u8 i, version;
    for (i = 0; i < players; i++)
    {
        version = gLinkPlayers[i].version;      // the low byte; the high one is the link's own (link.c adds 0x4000)
        if (version != gGameVersion && (version == VERSION_FIRE_RED || version == VERSION_LEAF_GREEN))
            return TRUE;
    }
    return FALSE;
}

//  white, as vanilla; the join's colour the first time the editions meet, until EditionsJoin_Shown
u16 EditionsJoin_Colour(u8 players)
{
    return (!FlagGet(FLAG_EDITIONS_MET) && EditionsMeet(players)) ? RGB_JOIN : RGB_WHITE;
}

void EditionsJoin_Shown(u8 players)
{
    if (EditionsMeet(players))
        FlagSet(FLAG_EDITIONS_MET);
}
