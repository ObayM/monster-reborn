#include "../decomp.h"

GAME_FN(0x43e5b0, THISCALL, uint32_t, DialogButton_Place, (uint8_t *self, uint32_t param_2, uint32_t param_3)) {
    uint32_t root = DialogButton_Pictures;
    uint8_t *table = (uint8_t *)FIELD(uint32_t, (uint8_t *)root, 0x8);
    uint32_t index = FIELD(uint32_t, self, 0x30);
    uint8_t *entry = table + (index << 5);
    uint32_t x = FIELD(uint32_t, entry, 0x4);
    uint32_t y = FIELD(uint32_t, entry, 0xc);

    FIELD(uint32_t, self, 0x18) = x + param_2;
    FIELD(uint32_t, self, 0x20) = y + param_3;
    return param_3;
}
