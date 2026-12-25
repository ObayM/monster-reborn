#include "../decomp.h"

GAME_FN(0x40cc60, CDECLCALL, int32_t, Selection_SetNumber, (int32_t index, uint32_t value)) {
    if (index < 0x80) {
        uint8_t *base = (uint8_t *)&GAME_VAR(uint16_t, Selection_Marks);
        uint16_t *entry = (uint16_t *)(base + (uint32_t)index * 2u);
        uint32_t packed = (*(uint8_t *)entry & 0x1fu) + (value << 8);
        *entry = (uint16_t)packed;
    }
    return index;
}
