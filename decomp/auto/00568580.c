#include "../decomp.h"

/* true if a card id is one of a small set of special ids */
GAME_FN(0x568580, CDECLCALL, uint32_t, Card_IsSpecialId_568580, (uint32_t idx)) {
    uint32_t id = CALL_CDECL((void *)0x4022e0, idx) & 0xffff;
    if ((int32_t)id <= 0x10c) {
        if (id == 0x10c || id == 0x6c || id == 0x101)
            return 1;
        return 0;
    }
    if (id == 0x281)
        return 1;
    return 0;
}
