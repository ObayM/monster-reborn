#include "../decomp.h"

/* CRT __crtGetStringTypeA-style wrapper: GetStringTypeW if supported, else emulates via GetStringTypeA */
GAME_FN(0x5cd94e, CDECLCALL, uint32_t, CrtGetStringType_5cd94e, (uint32_t dwInfoType, const uint16_t *src, int32_t cchSrc, uint16_t *charType, uint32_t codePage, uint32_t lcid)) {
    uint16_t local_type[2];
    uint32_t mode = GAME_VAR(uint32_t, 0xa53c78);
    uint32_t result;
    uint32_t size;
    char *buf1;
    char *buf2;
    uint16_t *end;

    if (mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0dc), 1, 0x5dde70, 1, local_type) != 0) {
            mode = 1;
        } else {
            if (CALL_STD(GAME_VAR(uint32_t, 0x5da0e0), 0, 1, 0x5f3298, 1, local_type) == 0)
                return 0;
            mode = 2;
        }
        GAME_VAR(uint32_t, 0xa53c78) = mode;
    }
    if (mode == 1) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da0dc), dwInfoType, src, cchSrc, charType);
    }
    if (mode != 2)
        return 0;

    if (codePage == 0)
        codePage = GAME_VAR(uint32_t, 0xa539ec);
    size = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codePage, 0x220, src, cchSrc, 0, 0, 0, 0);
    if (size == 0)
        return 0;

    buf1 = (char *)__builtin_alloca((size + 3) & ~3u);
    CALL_CDECL(0x5c9b50, buf1, 0, size);
    if (buf1 == NULL)
        return 0;

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codePage, 0x220, src, cchSrc, buf1, size, 0, 0) == 0)
        return 0;

    buf2 = (char *)__builtin_alloca((size * 2 + 2 + 3) & ~3u);
    if (buf2 == NULL)
        return 0;

    if (lcid == 0)
        lcid = GAME_VAR(uint32_t, 0xa539dc);
    end = (uint16_t *)(buf2 + (uint32_t)cchSrc * 2);
    *end |= 0xffff;
    end[-1] |= 0xffff;
    result = CALL_STD(GAME_VAR(uint32_t, 0x5da0e0), lcid, dwInfoType, buf1, size, buf2);
    if (end[-1] != 0xffff && *end == 0xffff) {
        CALL_CDECL(0x5c38c0, charType, buf2, (uint32_t)cchSrc * 2);
        return result;
    }
    return 0;
}
