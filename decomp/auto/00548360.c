#include "../decomp.h"

/* returns a byte field at offset 0x20c of the object */
GAME_FN(0x548360, THISCALL, uint8_t, DirectPad_IsReady, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x20c);
}
