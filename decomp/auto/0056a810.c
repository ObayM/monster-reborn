#include "../decomp.h"

GAME_FN(0x56a810, CDECLCALL, uint32_t, sub_56a810, (uint32_t param_1)) {
    uint32_t selector = param_1 & 1;
    uint32_t offset = selector * 0xd44;
    uint8_t *p = (uint8_t *)(0xa55d7a + offset);

    for (uint32_t i = 0; i < 5; i++, p += 0x90) {
        if ((*(uint32_t *)(p - 6) & 0xfff) != 0 && (p[0] & 2) != 0) {
            uint32_t v = CALL_CDECL(0x56f9e0, param_1, i) & 0xffff;
            if (v < 3 || v > 5) {
                return 0;
            }
        }
    }
    return 1;
}
