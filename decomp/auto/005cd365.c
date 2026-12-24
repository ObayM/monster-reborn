#include "../decomp.h"

/* formats a fixed-precision digit string, rounding from the next digit and normalizing the result */
GAME_FN(0x5cd365, CDECLCALL, uint32_t, FormatDigits_5cd365, (uint8_t *buf, int32_t count, uint8_t *ctx)) {
    uint8_t *digits = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x0c);
    uint8_t *dst = buf + 1;
    int32_t ebx = count;

    buf[0] = 0x30;

    if (count > 0) {
        uint32_t remaining = (uint32_t)count;
        ebx = 0;
        do {
            uint8_t c = *digits;
            if (c != 0) {
                *dst = c;
                digits++;
            } else {
                *dst = 0x30;
            }
            dst++;
            remaining--;
        } while (remaining != 0);
    }

    *dst = 0;

    if (ebx >= 0 && (int8_t)*digits >= 0x35) {
        do {
            dst--;
            if (*dst != 0x39) {
                (*dst)++;
                break;
            }
            *dst = 0x30;
        } while (1);
    }

    if (buf[0] == 0x31) {
        FIELD(uint32_t, ctx, 0x04) += 1;
        return (uint32_t)(uintptr_t)dst;
    } else {
        uint32_t len = CALL_CDECL(0x5c6070, (uint32_t)(uintptr_t)(buf + 1));
        return CALL_CDECL(0x5c38c0,
                          (uint32_t)(uintptr_t)buf,
                          (uint32_t)(uintptr_t)(buf + 1),
                          len + 1);
    }
}
