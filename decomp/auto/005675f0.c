#include "../decomp.h"

GAME_FN(0x5675f0, CDECLCALL, uint32_t, Card_IsToon, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    if (id >= 0x2d6 && id <= 0x2d8)
        return 1;
    if (id == 0x2fe)
        return 1;
    return 0;
}
