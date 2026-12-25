#include "../decomp.h"

GAME_FN(0x40cc90, CDECLCALL, uint32_t, Selection_GetNumber, (uint32_t index)) {
    uint32_t v = *(const uint16_t *)(ADDR(Selection_Marks) + index * 2);
    return v >> 8;
}
