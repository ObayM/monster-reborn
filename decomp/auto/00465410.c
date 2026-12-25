#include "../decomp.h"

/* compare two cards by their frame, for sorting */
GAME_FN(0x465410, CDECLCALL, int32_t, Compare_CardFrame, (uint32_t *a, uint32_t *b)) {
    uint32_t x = *a;
    uint16_t y = (uint16_t)CALL(Card_Frame, *b);
    return (int32_t)(uint16_t)CALL(Card_Frame, x) - y;
}
