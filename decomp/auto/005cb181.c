#include "../decomp.h"

/* CRT _GetStringTypeA wrapper: picks the A or W API once, then converts and calls GetStringTypeW if needed */
GAME_FN(0x5cb181, CDECLCALL, uint32_t, GetStringTypeA_5cb181, (uint32_t dwInfoType, const char *str, int32_t len, uint16_t *charType, uint32_t codePage, uint32_t lcid, int32_t wide)) {
    uint16_t local_type[2];
    uint32_t mode = GAME_VAR(uint32_t, 0xa53b54);
    if (mode == 0) {
        if (WIN32(GetStringTypeW, 1, 0x5dde70, 1, local_type)) {
            mode = 1;
        } else {
            if (!WIN32(GetStringTypeA, 0, 1, 0x5f3298, 1, local_type)) {
                return 0;
            }
            mode = 2;
        }
        GAME_VAR(uint32_t, 0xa53b54) = mode;
    }
    if (mode == 2) {
        if (lcid == 0) lcid = GAME_VAR(uint32_t, 0xa539dc);
        return WIN32(GetStringTypeA, lcid, dwInfoType, str, len, charType);
    }
    if (mode == 1) {
        uint32_t n;
        uint32_t flags;
        void *buf;
        uint32_t r;
        if (codePage == 0) codePage = GAME_VAR(uint32_t, 0xa539ec);
        flags = (wide != 0 ? 8u : 0u) + 1;
        n = WIN32(MultiByteToWideChar, codePage, flags, str, len, 0, 0);
        if (n == 0) return 0;
        buf = __builtin_alloca((n * 2 + 3) & ~3u);
        CALL(memset_5c9b50, buf, 0, n * 2);
        r = WIN32(MultiByteToWideChar, codePage, 1, str, len, buf, n);
        if (r == 0) return 0;
        return WIN32(GetStringTypeW, dwInfoType, buf, r, charType);
    }
    return 0;
}
