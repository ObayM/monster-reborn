#include "../decomp.h"

/* scans a table for an active entry whose lookup value is <= a threshold */
GAME_FN(0x5b2580, CDECLCALL, uint32_t, sub_5b2580, (uint8_t *param_1)) {
    uint8_t *tbl = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d74);
    int32_t *threshold_slot = (int32_t *)((uint8_t *)guest_frame() + 0x10);

    int32_t threshold = (int32_t)CALL_CDECL(0x56cdc0, (uint32_t)(param_1[2] & 1));
    *threshold_slot = threshold;
    if (threshold == 0) {
        return 0;
    }

    for (int32_t i = 0; i < 0x2d0; i += 0x90) {
        uint32_t c = param_1[2] & 1;
        uint32_t index = (uint32_t)i + (1u - c) * 0xd44u;

        uint16_t code = *(uint16_t *)(tbl + index) & 0x0fffu;
        uint8_t flags = *(uint8_t *)(tbl + index + 6);

        if ((flags & 2) != 0 && code != 0) {
            uint32_t r = CALL_CDECL(0x4026c0, (uint32_t)code);
            if ((uint16_t)r != 0) {
                r = CALL_CDECL(0x4026c0, (uint32_t)code);
                if ((int32_t)(r & 0xffffu) <= *threshold_slot) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
