#include "../decomp.h"

/* forwards a call to the object stored at offset 4, or returns 0 if none */
GAME_FN(0x542870, THISCALL, uint32_t, sub_542870, (uint8_t *self, uint32_t param_2)) {
    uint32_t obj = FIELD(uint32_t, self, 0x04);
    if (obj != 0) {
        return CALL_CDECL(0x5c5767, obj, param_2, 1);
    }
    return 0;
}
