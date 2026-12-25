#include "../decomp.h"

/* Wipes the deck and the copy counts kept for every card. */
GAME_FN(0x5bed00, CDECLCALL, uint32_t, Deck_Clear, (void)) {
    for (uint32_t i = 0; i < 1115; i++)
        (&Trunk_Cards)[i] &= 0xc0ff;

    Deck_SideCount = 0;
    Deck_MainCount = 0;
    Deck_FusionCount = 0;
    return 0;
}
