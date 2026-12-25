#include "../decomp.h"

/* returns 1 for codes 0x100..0x108, otherwise may lazily probe the object at self+0x24 once */
GAME_FN(0x548ac0, THISCALL, uint32_t, DirectPad_OnMessage, (uint8_t *self, uint32_t arg1, uint32_t code, uint32_t val, uint32_t arg4)) {
    if (code >= 0x100 && code <= 0x108) {
        return 1;
    }
    if (code == 0x1c && val != 0 && FIELD(uint8_t, self, 0x298) == 0) {
        uint32_t obj = FIELD(uint32_t, self, 0x24);
        if (obj != 0) {
            uint32_t *vtbl = *(uint32_t **)obj;
            FIELD(uint8_t, self, 0x298) = (CALL_THIS(vtbl[7], vtbl, obj) == 0);
        }
    }
    return 0;
}
