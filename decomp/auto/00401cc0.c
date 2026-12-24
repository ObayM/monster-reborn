#include "../decomp.h"

/* converts a UTF-16 string to the ANSI code page into a buffer, returns HRESULT */
GAME_FN(0x401cc0, CDECLCALL, uint32_t, WCharToAnsi_401cc0, (uint8_t *out, const uint16_t *in, int32_t count))
{
    if (out == 0 || in == 0 || count < 1)
        return 0x80070057u;

    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), 0, 0, (uint32_t)in, 0xffffffffu,
                          (uint32_t)out, (uint32_t)count, 0, 0);
    out[(uint32_t)count - 1u] = 0;
    return (r != 0) ? 0u : 0x80004005u;
}
