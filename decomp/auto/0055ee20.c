#include "../decomp.h"

/* validates an argument and forwards it to the object's virtual handler */
GAME_FN(0x55ee20, THISCALL, uint32_t, Sound_SetFrequency, (uint8_t *self, uint32_t value)) {
    uint8_t *obj = *(uint8_t **)(self + 4);
    if (obj == 0) {
        return 1;
    }
    if ((value >= 0x64 && value <= 0x186a0) || value == 0) {
        uint32_t *vtbl = *(uint32_t **)obj;
        if (CALL_STD(vtbl[0x11], obj, value) == 0) {
            return 0;
        }
    }
    return 2;
}
