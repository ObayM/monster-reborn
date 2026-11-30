#include "../decomp.h"

/* forwards ECX (this) and three args to 0x465610, adding fixed trailing args chosen by a flag byte */
GAME_FN(0x4655d0, THISCALL, uint32_t, sub_4655d0, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t flag)) {
    if ((uint8_t)flag != 0) {
        return CALL_THIS(0x465610, self, a, b, c, 0xfffffffe, 0xffffffff, 0xffffffff, 0);
    }
    return CALL_THIS(0x465610, self, a, b, c, 0xffffffff, 0xffffffff, 0xffffffff, 0);
}
