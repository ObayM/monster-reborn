#include "../decomp.h"

GAME_FN(0x568580, CDECLCALL, uint32_t, Card_IsFusionSubstitute, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    if ((int32_t)id <= 0x10c) {
        if (id == 0x10c || id == 0x6c || id == 0x101)
            return 1;
        return 0;
    }
    if (id == 0x281)
        return 1;
    return 0;
}
