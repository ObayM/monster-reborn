#include "../decomp.h"

GAME_FN(0x401c70, CDECLCALL, uint32_t, AnsiToWide_401c70, (uint16_t *dst, const char *src, int dstCount)) {
    if (dst == NULL || src == NULL || dstCount < 1) {
        return 0x80070057u;
    }

    uint32_t result = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4),
                               0u, 0u, src, 0xffffffffu, dst, (uint32_t)dstCount);

    dst[dstCount - 1] = 0;

    uint32_t mask = (result != 0) ? 0xffffffffu : 0u;
    return (mask & 0x7fffbffbu) + 0x80004005u;
}
