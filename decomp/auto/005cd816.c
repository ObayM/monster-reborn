#include "../decomp.h"

/* Reads one locale setting: mode 0 parses up to 4 digits into a byte, mode 1 returns a malloc'd copy of a string */
GAME_FN(0x5cd816, CDECLCALL, int32_t, Locale_ReadSetting, (int32_t mode, uint32_t lcid, uint32_t lctype, uint8_t *out)) {
    char buf[128];
    if (mode == 1) {
        uint32_t on_heap = 0;
        char *src = buf;
        uint32_t length = CALL(Locale_GetInfoA, lcid, lctype, buf, 0x80, 0);
        if (length == 0) {
            uint32_t err = WIN32(GetLastError);
            if (err != 0x7a) return -1;   /* ERROR_INSUFFICIENT_BUFFER: ask for the size first */
            length = CALL(Locale_GetInfoA, lcid, lctype, 0, 0, 0);
            if (length == 0) return -1;
            src = (char *)CALL(Crt_Malloc, length);
            if (src == NULL) return -1;
            on_heap = 1;
            length = CALL(Locale_GetInfoA, lcid, lctype, src, length, 0);
            if (length == 0) {
                CALL(Crt_Free, src);
                return -1;
            }
        }
        {
            uint32_t copy = CALL(Crt_Malloc, length);
            *(uint32_t *)out = copy;
            if (copy != 0) {
                CALL(Crt_StrNCopy, copy, src, length);
                if (on_heap) CALL(Crt_Free, src);
                return 0;
            }
            if (on_heap == 0) return -1;
            CALL(Crt_Free, src);
            return -1;
        }
    }
    if (mode != 0) return -1;

    uint32_t p = ADDR(Locale_SettingBuffer);
    uint32_t read = CALL(Locale_GetInfoW, lcid, lctype, (uint16_t *)p, 4, 0);
    if (read == 0) return -1;
    *out = 0;
    do {
        uint8_t c = *(uint8_t *)p;
        uint32_t type;
        if (Locale_MaxCharBytes > 1) {
            type = CALL(Char_GetTypeMask, c, 4);
        } else {
            type = *(uint8_t *)(uintptr_t)(Ctype_Table + (uint32_t)c * 2) & 4;
        }
        if (type == 0) break;
        *out = (uint8_t)((uint8_t)(*out * 10) + c - 0x30);
        p += 2;
    } while ((int32_t)p < ADDR(Locale_DefaultMonetaryStr));
    return 0;
}
