#include "../decomp.h"

GAME_FN(0x40cac0, CDECLCALL, uint32_t, sub_40cac0, (void)) {
    uint32_t idx = GAME_VAR(uint16_t, Selection_Picked);
    uint32_t b = GAME_VAR(uint8_t, Selection_Marks + idx * 2);
    return b & 0x1f;
}
