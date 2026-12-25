#include "../decomp.h"

GAME_FN(0x5bed00, CDECLCALL, uint32_t, Deck_Clear, (void)) {
    uint16_t *p = &GAME_VAR(uint16_t, Trunk_Cards);

    do {
        *p = (uint16_t)(*p & 0xc0ffu);
        ++p;
    } while ((uint32_t)p < 0xa54582u);

    GAME_VAR(uint16_t, Deck_SideCount) = 0;
    GAME_VAR(uint16_t, Deck_MainCount) = 0;
    GAME_VAR(uint16_t, Deck_FusionCount) = 0;
    return 0;
}
