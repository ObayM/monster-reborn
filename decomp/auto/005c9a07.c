#include "../decomp.h"

/* Binary-searches the built-in locale table (keyed by LCID) for a string for the given LCTYPE;
   if none (or bad size), falls back to GetLocaleInfoA. STDCALL, 4 args. */
GAME_FN(0x5c9a07, STDCALL, int, Locale_GetTableString_5c9a07,
        (uint32_t lcid, uint32_t lctype, char *buf, int cch))
{
    int lo = 0;
    int hi = 0x1a;
    const uint8_t *table = (const uint8_t *)0x5f1370;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const uint8_t *entry = table + mid * 0x2c;
        uint32_t key = *(const uint32_t *)entry;

        if (lcid == key) {
            const char *src;
            switch (lctype) {
            case 1:      src = (const char *)(entry + 0x04); break;
            case 3:      src = (const char *)(entry + 0x10); break;
            case 7:      src = (const char *)(entry + 0x18); break;
            case 0xb:    src = (const char *)(entry + 0x1c); break;
            case 0x1001: src = *(const char *const *)(entry + 0x0c); break;
            case 0x1002: src = *(const char *const *)(entry + 0x14); break;
            case 0x1004: src = (const char *)(entry + 0x24); break;
            default:     src = (const char *)0; break;
            }

            if (src != (const char *)0 && cch >= 1) {
                CALL_CDECL(0x5c3700, buf, src, (uint32_t)(cch - 1));
                buf[cch - 1] = '\0';
                return 1;
            }
            return (int)CALL_STD(GAME_VAR(uint32_t, 0x5da108), lcid, lctype, buf, (uint32_t)cch);
        }

        if (lcid < key)
            hi = mid - 1;
        else
            lo = mid + 1;
    }

    return (int)CALL_STD(GAME_VAR(uint32_t, 0x5da108), lcid, lctype, buf, (uint32_t)cch);
}
