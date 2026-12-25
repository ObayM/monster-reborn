#include "../decomp.h"

/* CRT _GetStringTypeA wrapper: picks the A or W API once, then converts and calls GetStringTypeW if needed */
GAME_FN(0x5cb181, CDECLCALL, uint32_t, Crt_GetStringTypeA, (uint32_t dwInfoType, const char *str, int32_t len, uint16_t *charType, uint32_t codePage, uint32_t lcid, int32_t wide)) {
    uint16_t probe[2];
    uint32_t mode = Crt_CachedCodePage;
    if (mode == 0) {
        if (WIN32(GetStringTypeW, 1, ADDR(Crt_CharTypes), 1, probe)) {
            mode = 1;
        } else if (!WIN32(GetStringTypeA, 0, 1, ADDR(DeckTable_SearchText), 1, probe)) {
            return 0;
        } else {
            mode = 2;
        }
        Crt_CachedCodePage = mode;
    }
    if (mode == 2) {
        if (lcid == 0)
            lcid = Locale_CtypeId;
        return WIN32(GetStringTypeA, lcid, dwInfoType, str, len, charType);
    }
    if (mode != 1)
        return 0;
    if (codePage == 0)
        codePage = Locale_CodePage;
    uint32_t flags = (wide != 0 ? 8u : 0u) + 1;
    uint32_t wide_count = WIN32(MultiByteToWideChar, codePage, flags, str, len, 0, 0);
    if (wide_count == 0)
        return 0;
    uint16_t *wide_text = __builtin_alloca((wide_count * 2 + 3) & ~3u);
    CALL(Crt_MemSet, wide_text, 0, wide_count * 2);
    uint32_t count = WIN32(MultiByteToWideChar, codePage, 1, str, len, wide_text, wide_count);
    if (count == 0)
        return 0;
    return WIN32(GetStringTypeW, dwInfoType, wide_text, count, charType);
}
