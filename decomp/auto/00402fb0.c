#include "../decomp.h"

/* constructs an object at param_1 from a temporary built by sub_560aa0, then releases the temporary's refcounted buffer */
GAME_FN(0x402fb0, CDECLCALL, uint8_t *, sub_402fb0, (uint8_t *out, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t tmp[16];
    uint8_t *buf;
    uint8_t c;

    tmp[0] = (uint8_t)a4;
    FIELD(uint32_t, tmp, 4) = 0;
    FIELD(uint32_t, tmp, 8) = 0;
    FIELD(uint32_t, tmp, 12) = 0;
    CALL(Int64_ToStringPadded, a2, a3, tmp, a4);
    out[0] = tmp[0];
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 12) = 0;
    CALL(String_AssignSub, out, tmp, 0, GAME_VAR(uint32_t, String_NoPosition));
    buf = (uint8_t *)FIELD(uint32_t, tmp, 4);
    if (buf != NULL) {
        c = buf[-1];
        if (c != 0 && c != 0xff) {
            buf[-1] = (uint8_t)(c - 1);
            return out;
        }
        CALL(Mem_Free, buf - 1);
    }
    return out;
}
