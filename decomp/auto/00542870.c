#include "../decomp.h"

/* From the current position. */
GAME_FN(0x542870, THISCALL, uint32_t, GameFile_Seek, (uint8_t *self, uint32_t param_2)) {
    uint32_t obj = FIELD(uint32_t, self, 0x04);
    if (obj != 0) {
        return CALL(Crt_FSeek, obj, param_2, 1);
    }
    return 0;
}
