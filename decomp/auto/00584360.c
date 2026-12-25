#include "../decomp.h"

GAME_FN(0x584360, CDECLCALL, uint32_t, sub_584360, (uint32_t p)) {
    uint32_t result = p;
    if ((FIELD(uint8_t, (void *)p, 4) & 4) == 0) {
        uint16_t w = FIELD(uint16_t, (void *)p, 2);
        uint32_t arg = (p & 0xffff0000u) | (((uint32_t)w << 15) & 0xffffu) | 0x60u;
        result = CALL(Event_Post_5b9170, arg, 0u, 0u, 0u);
    }
    return result & 0xffff0000u;
}
