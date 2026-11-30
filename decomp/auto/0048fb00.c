#include "../decomp.h"

/* allocates a 0x24-byte object, and on the first call also (re)creates a shared global helper object */
GAME_FN(0x48fb00, CDECLCALL, uint32_t, sub_48fb00_48fb00, (uint32_t param_1, uint32_t param_2)) {
    uint32_t *obj = (uint32_t *)CALL_CDECL(0x54a1d0, 0x24);
    if (obj == NULL) {
        return 0;
    }
    obj[1] = param_1;
    obj[2] = 0;
    obj[3] = param_2;
    obj[0] = 0x5dbe00;

    uint32_t old = GAME_VAR(uint32_t, 0x5f6d68);
    GAME_VAR(uint32_t, 0x5f6d68) = old + 1;
    if (old == 0) {
        uint8_t flag = GAME_VAR(uint8_t, 0x5f6d60);
        GAME_VAR(uint8_t, 0x5f6d60) = 0;
        if (flag != 0) {
            uint32_t *prev = GAME_VAR(uint32_t *, 0x5f6d64);
            GAME_VAR(uint32_t *, 0x5f6d64) = NULL;
            if (prev != NULL) {
                uint32_t *vt = (uint32_t *)*prev;
                CALL_THIS(vt[1], prev, 1);
            }
        } else {
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
        }
        uint32_t mem = CALL_CDECL(0x54a1d0, 0x18);
        uint32_t res;
        if (mem != 0) {
            res = CALL_THIS(0x4a6a50, mem);
        } else {
            res = 0;
        }
        GAME_VAR(uint32_t, 0x5f6d64) = res;
        GAME_VAR(uint8_t, 0x5f6d60) = 1;
    }
    obj[4] = 0;
    obj[5] = 0;
    obj[6] = 0;
    obj[7] = 0;
    return (uint32_t)obj;
}
