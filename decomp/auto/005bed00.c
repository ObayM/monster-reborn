#include "../decomp.h"

GAME_FN(0x5bed00, CDECLCALL, uint32_t, Deck_Clear, (void)) {
    uint16_t *p = &Trunk_Cards;

    do {
        *p = (uint16_t)(*p & 0xc0ffu);
        ++p;
    } while ((uint32_t)p < ADDR(Trunk_CardFlagsEnd));

    Deck_SideCount = 0;
    Deck_MainCount = 0;
    Deck_FusionCount = 0;
    return 0;
}
