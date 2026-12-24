#include "../decomp.h"

/* builds a temporary source descriptor from a coordinate pair, blits through this+0x3d4, then destroys temporaries */
GAME_FN(0x47c0d0, THISCALL, uint32_t, sub_47c0d0, (uint8_t *self, uint32_t param1, uint32_t param2, uint32_t *param3)) {
    uint32_t localObj[0x64 / 4];
    uint8_t *localBytes = (uint8_t *)localObj;

    CALL_THIS(0x560e50, localObj);
    CALL_THIS(0x564690, self, localBytes + 0xc, param1, &param2);
    CALL_THIS(0x560ed0, localObj);

    uint32_t v0 = param3[0];
    uint32_t v1 = param3[1];
    CALL_THIS(0x4b3170, self + 0x3d4, localObj, v0, v1, 0, 0, 0);

    FIELD(uint32_t, localObj, 0x0) = 0x5db48c;

    CALL_THIS(0x544a40, localBytes + 0xc);
    return CALL_THIS(0x4969f0, localObj);
}
