#include "../decomp.h"

GAME_FN(0x598ed0, CDECLCALL, int32_t, Ritual_Find, (uint32_t idx)) {
    uint32_t *entry = (uint32_t *)ADDR(Ritual_List);
    int32_t i = 0;

    if ((*entry & 0x3ffe000) != 0) {
        for (;;) {
            uint32_t id = CALL(Card_Kind, idx);
            uint32_t cur = *entry;
            if ((uint16_t)((cur >> 13) & 0x1fff) == (uint16_t)id) {
                return i;
            }
            uint32_t next = entry[1];
            entry++;
            i++;
            if ((next & 0x3ffe000) == 0) {
                break;
            }
        }
    }
    return -1;
}
