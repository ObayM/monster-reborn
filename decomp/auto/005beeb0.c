#include "../decomp.h"

GAME_FN(0x5beeb0, CDECLCALL, uint32_t, Cursor_GetCard, (void)) {
    uint32_t p = GAME_VAR(uint32_t, Cursor_CardObject);
    if (p != 0) {
        return (p & 0xffff0000u) | (uint32_t)*(uint16_t *)(p + 0x10);
    }
    return 0;
}
