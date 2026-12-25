#include "../decomp.h"

/* Only usable against the other player's side of the field */
GAME_FN(0x5831f0, CDECLCALL, uint32_t, CanUse_DarkSpiritOfTheSilent, (uint8_t *effect)) {
    uint16_t at = *(uint16_t *)(effect + 2);
    if ((at & 0xfc0) != 0x480)
        return 0;
    uint32_t side = effect[0x10];
    if (side == (at & 1))
        return 0;
    return CALL(Place_CanBeTargeted, side, effect[0x11]) != 0;
}
