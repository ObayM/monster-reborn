#include "../types/duel.h"

GAME_FN(0x582bf0, CDECLCALL, uint32_t, CanUse_FairyBox, (Effect *effect)) {
    if (effect->part != 1) {
        return 1;
    }
    if ((effect->from & 0xfc0) != 0x480) {
        return 0;
    }
    return FIELD(uint8_t, effect, 0x10) != effect->player;
}
