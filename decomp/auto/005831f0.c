#include "../types/duel.h"

/* Only usable against the other player's side of the field */
GAME_FN(0x5831f0, CDECLCALL, uint32_t, CanUse_DarkSpiritOfTheSilent, (Effect *effect)) {
    if (effect->index != 0x12) {
        return 0;
    }

    uint32_t side = (uint8_t)effect->value;
    if (side == effect->player) {
        return 0;
    }
    return CALL(Place_CanBeTargeted, side, (uint8_t)(effect->value >> 8)) != 0;
}
