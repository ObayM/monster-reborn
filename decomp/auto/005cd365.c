#include "../decomp.h"

/* formats a fixed-precision digit string, rounding from the next digit and normalizing the result */
GAME_FN(0x5cd365, CDECLCALL, uint32_t, Float_RoundDigits, (uint8_t *buf, int32_t count, uint8_t *ctx)) {
    uint8_t *digits = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x0c);
    uint8_t *dst = buf + 1;
    int32_t left = count;

    buf[0] = '0';

    if (count > 0) {
        uint32_t remaining = (uint32_t)count;
        left = 0;
        do {
            uint8_t c = *digits;
            if (c != 0) {
                *dst = c;
                digits++;
            } else {
                *dst = '0';
            }
            dst++;
            remaining--;
        } while (remaining != 0);
    }

    *dst = 0;

    if (left >= 0 && (int8_t)*digits >= '5') {
        do {
            dst--;
            if (*dst != '9') {
                (*dst)++;
                break;
            }
            *dst = '0';
        } while (1);
    }

    if (buf[0] == '1') {
        FIELD(uint32_t, ctx, 0x04) += 1;
        return (uint32_t)(uintptr_t)dst;
    }
    uint32_t len = CALL(Crt_StrLen, (uint32_t)(uintptr_t)(buf + 1));
    return CALL(Mem_MoveBytes, (uint32_t)(uintptr_t)buf, (uint32_t)(uintptr_t)(buf + 1), len + 1);
}
