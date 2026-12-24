#include "../decomp.h"

/* builds a 16-bit-id + payload buffer, notifies a helper with the id, then passes the buffer and its length to another routine */
GAME_FN(0x5bd090, CDECLCALL, uint32_t, sub_5bd090, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint8_t buf[256];
    buf[0] = (uint8_t)param_1;
    buf[1] = (uint8_t)(param_1 >> 8);
    if (param_3 > 0) {
        CALL_CDECL(0x5bde10, (uint32_t)(uintptr_t)(buf + 2), param_2, (uint32_t)param_3);
    }
    CALL_CDECL(0x5bd0f0, param_1 & 0xffffu, 1u);
    return CALL_CDECL(0x443e40, (uint32_t)(uintptr_t)buf, (uint32_t)param_3 + 2u);
}
