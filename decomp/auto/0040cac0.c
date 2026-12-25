#include "../decomp.h"

GAME_FN(0x40cac0, CDECLCALL, uint32_t, Selection_GetPickedType, (void)) {
    uint32_t idx = Selection_Picked;
    uint32_t b = GAME_VAR(uint8_t, ADDR(Selection_Marks) + idx * 2);
    return b & 0x1f;
}
