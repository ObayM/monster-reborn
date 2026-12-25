#include "../decomp.h"

GAME_FN(0x5beeb0, CDECLCALL, uint32_t, Cursor_GetCard, (void)) {
    uint32_t object = Cursor_CardObject;
    if (object == 0) return 0;
    return (object & 0xffff0000u) | (uint32_t)FIELD(uint16_t, object, 0x10);
}
