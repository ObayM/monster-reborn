#include "../decomp.h"

/* evaluates a card's state and calls Player_Draw with a flag derived from the card id, unless bit 2 of the card's flags is set */
GAME_FN(0x5887c0, CDECLCALL, uint32_t, sub_5887c0, (uint32_t ptr)) {
    uint32_t esi = 0;
    uint32_t edi = *(uint8_t *)(ptr + 6) & 1;
    uint8_t flags = *(uint8_t *)(ptr + 4);
    uint32_t id, ret;

    if (flags & 4) {
        return ptr & 0xffff0000;
    }
    id = CALL(Card_Kind, (uint32_t)*(uint16_t *)ptr) & 0xffff;
    if (id == 0x21b) {
        esi = 1;
    } else if (id == 0x3f2) {
        esi = 2;
    } else if (id == 0x5a7) {
        esi = 1;
    }
    ret = CALL(Player_Draw, edi, esi);
    return ret & 0xffff0000;
}
