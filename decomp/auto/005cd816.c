#include "../decomp.h"

/* Fetches a value from a 2-arg source: mode 0 parses a up-to-4-digit number (stored in a byte), mode 1 returns a malloc'd copy of a string */
GAME_FN(0x5cd816, CDECLCALL, int32_t, Locale_ReadSetting, (int32_t mode, uint32_t a, uint32_t b, uint8_t *out)) {
    char buf[128];
    if (mode == 1) {
        uint32_t flag = 0;
        char *src = buf;
        uint32_t n = CALL(Locale_GetInfoA, a, b, buf, 0x80, 0);
        if (n == 0) {
            uint32_t err = WIN32(GetLastError);
            if (err != 0x7a) return -1;
            n = CALL(Locale_GetInfoA, a, b, 0, 0, 0);
            if (n == 0) return -1;
            src = (char *)CALL(Crt_Malloc, n);
            if (src == NULL) return -1;
            flag = 1;
            n = CALL(Locale_GetInfoA, a, b, src, n, 0);
            if (n == 0) {
                CALL(Crt_Free, src);
                return -1;
            }
        }
        {
            uint32_t d = CALL(Crt_Malloc, n);
            *(uint32_t *)out = d;
            if (d != 0) {
                CALL(Crt_StrNCopy, d, src, n);
                if (flag) CALL(Crt_Free, src);
                return 0;
            }
            if (flag == 0) return -1;
            CALL(Crt_Free, src);
            return -1;
        }
    }
    if (mode != 0) return -1;
    {
        uint32_t p = 0xa53c6c;
        uint32_t r = CALL(Locale_GetInfoW, a, b, p, 4, 0);
        if (r == 0) return -1;
        *out = 0;
        do {
            uint8_t c = *(uint8_t *)p;
            uint32_t t;
            if (Locale_MaxCharBytes > 1) {
                t = CALL(Char_GetTypeMask, (uint32_t)c, 4);
            } else {
                uint32_t tbl = Ctype_Table;
                t = (uint32_t)(*(uint8_t *)(tbl + (uint32_t)c * 2)) & 4;
            }
            if (t == 0) break;
            *out = (uint8_t)((uint8_t)(*out * 10) + c - 0x30);
            p += 2;
        } while ((int32_t)p < 0xa53c74);
        return 0;
    }
}
