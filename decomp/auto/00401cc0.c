#include "../decomp.h"

/* converts a UTF-16 string to the ANSI code page into a buffer, returns HRESULT */
GAME_FN(0x401cc0, CDECLCALL, uint32_t, String_WideToAnsi, (uint8_t *out, const uint16_t *in, int32_t count)) {
    if (out == NULL || in == NULL || count < 1)
        return 0x80070057u;

    uint32_t converted = WIN32(WideCharToMultiByte, 0, 0, in, 0xffffffffu, out, count, 0, 0);

    out[count - 1] = 0;
    return (converted != 0) ? 0u : 0x80004005u;
}
