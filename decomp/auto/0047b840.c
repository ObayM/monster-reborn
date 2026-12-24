#include "../decomp.h"

/* allocates and initialises an inner object, then initialises the caller-supplied holder */
GAME_FN(0x47b840, STDCALL, uint32_t, sub_47b840, (uint8_t *param_1)) {
    uint8_t *obj = (uint8_t *)CALL_CDECL(0x54a1d0, 0x70);
    if (obj != 0) {
        CALL_THIS(0x562ff0, obj);
        FIELD(uint32_t, obj, 0x00) = 0x5dba20;
        FIELD(uint32_t, obj, 0x10) = 0;
        FIELD(uint32_t, obj, 0x1c) = 2;
    } else {
        obj = 0;
    }
    FIELD(uint32_t, param_1, 0x04) = (uint32_t)obj;
    FIELD(uint32_t, param_1, 0x00) = 0x5da904;
    FIELD(uint32_t, param_1, 0x0c) = (uint32_t)param_1;
    FIELD(uint32_t, param_1, 0x08) = (uint32_t)param_1;
    return (uint32_t)param_1;
}
