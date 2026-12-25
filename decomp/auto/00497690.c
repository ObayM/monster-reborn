#include "../decomp.h"

GAME_FN(0x497690, THISCALL, uint32_t, Canvas_SetKeyColor, (uint8_t *self, uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t value = (((param1 & 0xffu) << 8) | (param2 & 0xffffu));
    value = (value << 8) | (param3 & 0xffffffu);
    FIELD(uint32_t, self, 0x50) = value;
    return 0;
}
