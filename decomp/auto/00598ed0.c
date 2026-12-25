#include "../decomp.h"

GAME_FN(0x598ed0, CDECLCALL, int32_t, Ritual_Find, (uint32_t idx)) {
    uint32_t *entry = (uint32_t *)ADDR(Ritual_List);
    int32_t i = 0;

    if ((*entry & 0x3ffe000) == 0) {
        return -1;
    }
    for (;;) {
        uint16_t kind = (uint16_t)CALL(Card_Kind, idx);
        if ((uint16_t)(*entry >> 13 & 0x1fff) == kind) {
            return i;
        }
        entry++;
        i++;
        if ((*entry & 0x3ffe000) == 0) {
            break;
        }
    }
    return -1;
}
