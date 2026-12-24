#include "../decomp.h"

/* evaluates a card's state and calls sub_578b60 with a flag derived from the card id, unless bit 2 of the card's flags is set */
GAME_FN(0x5887c0, CDECLCALL, uint32_t, sub_5887c0, (uint32_t ptr)) {
    uint32_t esi = 0;
    uint32_t edi = *(uint8_t *)(ptr + 6) & 1;
    uint8_t flags = *(uint8_t *)(ptr + 4);
    uint32_t id, ret;

    if (flags & 4) {
        return ptr & 0xffff0000;
    }
    id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)ptr) & 0xffff;
    if (id == 0x21b) {
        esi = 1;
    } else if (id == 0x3f2) {
        esi = 2;
    } else if (id == 0x5a7) {
        esi = 1;
    }
    ret = CALL_CDECL(0x578b60, edi, esi);
    return ret & 0xffff0000;
}
