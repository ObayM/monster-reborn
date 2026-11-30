#include "../decomp.h"

/* CRT helper: GetLocaleInfoW wrapper that falls back to GetLocaleInfoA plus MultiByteToWideChar */
GAME_FN(0x5cf17c, CDECLCALL, int32_t, CrtGetLocaleInfoW_5cf17c, (uint32_t lcid, uint32_t lctype, uint16_t *out, int32_t cch, uint32_t cp)) {
    uint32_t mode = GAME_VAR(uint32_t, 0xa53ca0);
    if (mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0a8), 0, 1, 0, 0) != 0) {
            mode = 1;
        } else {
            if (CALL_STD(GAME_VAR(uint32_t, 0x5da108), 0, 1, 0, 0) == 0)
                return 0;
            mode = 2;
        }
        GAME_VAR(uint32_t, 0xa53ca0) = mode;
    }
    if (mode == 1) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da0a8), lcid, lctype, out, cch);
    }
    if (mode != 2)
        return 0;
    if (cp == 0)
        cp = GAME_VAR(uint32_t, 0xa539ec);
    uint32_t n = CALL_STD(GAME_VAR(uint32_t, 0x5da108), lcid, lctype, 0, 0);
    if (n == 0)
        return 0;
    char *buf = (char *)__builtin_alloca((n + 3) & ~3u);
    if (buf == NULL)
        return 0;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da108), lcid, lctype, buf, n) == 0)
        return 0;
    if (cch == 0) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), cp, 1, buf, 0xffffffff, 0, 0);
    }
    return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), cp, 1, buf, 0xffffffff, out, cch);
}
