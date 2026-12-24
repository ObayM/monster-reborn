#include "../decomp.h"

/* forwards to 0x490e60 with this adjusted by the dword stored just before the object */
GAME_FN(0x490e50, THISCALL, uint32_t, sub_490e50, (uint32_t *self)) {
    uint32_t adj = self[0 - 1];
    return CALL_THIS(0x490e60, (uint8_t *)self - adj);
}
