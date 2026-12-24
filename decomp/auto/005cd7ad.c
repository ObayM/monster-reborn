#include "../decomp.h"

/* converts one UTF-16 code unit to a narrow char with the active code page, error 0x2a on failure */
GAME_FN(0x5cd7ad, CDECLCALL, int32_t, WideCharToMultiByte_5cd7ad, (char *out, uint32_t wch)) {
    if (out == NULL) {
        return 0;
    }
    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        if ((wch & 0xffff) > 0xff) {
            uint32_t errp = CALL_CDECL(0x5c8513);
            *(uint32_t *)(uintptr_t)errp = 0x2a;
            return -1;
        }
        *out = (char)(wch & 0xff);
        return 1;
    }
    {
        int32_t usedDefault = 0;
        int32_t n = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0),
                                      GAME_VAR(uint32_t, 0xa539ec),
                                      0x220u,
                                      (uint32_t)(uintptr_t)&wch,
                                      1u,
                                      (uint32_t)(uintptr_t)out,
                                      GAME_VAR(uint32_t, 0x5f11f4),
                                      0u,
                                      (uint32_t)(uintptr_t)&usedDefault);
        if (n != 0 && usedDefault == 0) {
            return n;
        }
    }
    {
        uint32_t errp = CALL_CDECL(0x5c8513);
        *(uint32_t *)(uintptr_t)errp = 0x2a;
        return -1;
    }
}
