#include "../decomp.h"

GAME_FN(0x56a9e0, CDECLCALL, int32_t, Field_FindSetReady, (uint32_t param_1, uint32_t param_2)) {
    int32_t i = 5;
    uint8_t *entry = (uint8_t *)ADDR(SpellPlace_Flags) + (param_1 & 1) * 0xd44u;

    for (;;) {
        uint16_t id = (uint16_t)CALL(Card_FromKind, param_2);

        if ((uint16_t)(*(uint32_t *)(entry - 6) & 0xfffu) == id) {
            uint16_t flags = *(uint16_t *)entry;
            if ((flags & 0x2u) == 0 &&
                (*(uint8_t *)(entry + 0x86) & 0x20u) == 0 &&
                (flags & 0x400u) != 0) {
                return i;
            }
        }

        i++;
        entry += 0x90;
        if (i > 10) {
            return -1;
        }
    }
}
