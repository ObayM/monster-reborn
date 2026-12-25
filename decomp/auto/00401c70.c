#include "../decomp.h"

/* converts an ANSI string to UTF-16 into a buffer, returns S_OK or E_FAIL */
GAME_FN(0x401c70, CDECLCALL, uint32_t, String_AnsiToWide, (uint16_t *dst, const char *src, int32_t dstCount)) {
    if (dst == NULL || src == NULL || dstCount < 1)
        return 0x80070057u;

    uint32_t converted = WIN32(MultiByteToWideChar, 0, 0, src, 0xffffffffu, dst, dstCount);

    dst[dstCount - 1] = 0;
    return (converted != 0) ? 0u : 0x80004005u;
}
