#include "../decomp.h"

/* initializes one of two 4KB buffered streams backed by shared global buffers */
GAME_FN(0x5cb2ca, CDECLCALL, uint32_t, Stream_Init_5cb2ca, (uint8_t *self)) {
    uint32_t idx;
    uint32_t *slot;

    if (CALL_CDECL(0x5cd72b, FIELD(uint32_t, self, 0x10)) == 0)
        return 0;
    if (self == (uint8_t *)0x5f1c38) {
        idx = 0;
    } else {
        if (self != (uint8_t *)0x5f1c58)
            return 0;
        idx = 1;
    }
    GAME_VAR(uint32_t, 0x0a53b50) = GAME_VAR(uint32_t, 0x0a53b50) + 1;
    if ((FIELD(uint16_t, self, 0x0c) & 0x10c) != 0)
        return 0;
    slot = &GAME_VAR(uint32_t, 0x0a53b58) + idx;
    if (*slot == 0) {
        uint32_t p = CALL_CDECL(0x5c5b32, (uint32_t)0x1000);
        *slot = p;
        if (p == 0) {
            uint32_t inline_buf = (uint32_t)(self + 0x14);
            FIELD(uint32_t, self, 0x08) = inline_buf;
            FIELD(uint32_t, self, 0x00) = inline_buf;
            FIELD(uint32_t, self, 0x18) = 2;
            FIELD(uint32_t, self, 0x04) = 2;
            goto done;
        }
    }
    {
        uint32_t p = *slot;
        FIELD(uint32_t, self, 0x18) = 0x1000;
        FIELD(uint32_t, self, 0x08) = p;
        FIELD(uint32_t, self, 0x00) = p;
        FIELD(uint32_t, self, 0x04) = 0x1000;
    }
done:
    FIELD(uint16_t, self, 0x0c) = (uint16_t)(FIELD(uint16_t, self, 0x0c) | 0x1102);
    return 1;
}
