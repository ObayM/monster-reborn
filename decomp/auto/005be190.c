#include "../decomp.h"

/* how many copies a deck may have */
GAME_FN(0x5be190, CDECLCALL, uint32_t, Card_GetLimit, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    uint32_t i = 0;
    uint32_t p = ADDR(Card_Limits);
    for (;;) {
        if (id == (uint32_t)FIELD(uint16_t, (void *)p, 0)) {
            break;
        }
        p += 4;
        i++;
        if (!((int32_t)p < STR(0x5efc64, "<FONT color=\"#808080\">"))) {
            return 3;
        }
    }
    if (GAME_VAR(uint8_t, 0xa54dae) == 0 && FIELD(uint16_t, (void *)0x5efbce, i * 4) == 0) {
        return 1;
    }
    return FIELD(uint16_t, (void *)0x5efbce, i * 4);
}
