#include "../decomp.h"

GAME_FN(0x5b35e0, CDECLCALL, uint32_t, sub_5b35e0, (uint16_t *card, uint32_t arg2)) {
    if (arg2 == 0) {
        return 0;
    }
    if (CALL_CDECL(0x59dd20, card, 1u - (FIELD(uint8_t, card, 2) & 1)) == 0) {
        return 0;
    }
    return CALL_CDECL(0x5b3480, card, arg2);
}
