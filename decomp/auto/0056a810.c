#include "../decomp.h"

GAME_FN(0x56a810, CDECLCALL, uint32_t, Field_LetsDrillagoPass, (uint32_t param_1)) {
    uint32_t selector = param_1 & 1;
    uint32_t offset = selector * 0xd44;
    uint8_t *p = (uint8_t *)(ADDR(Place_Flags) + offset);

    for (uint32_t i = 0; i < 5; i++, p += 0x90) {
        if ((*(uint32_t *)(p - 6) & 0xfff) != 0 && (p[0] & 2) != 0) {
            uint32_t v = CALL(Monster_Attribute, param_1, i) & 0xffff;
            if (v < 3 || v > 5) {
                return 0;
            }
        }
    }
    return 1;
}
