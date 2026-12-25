#include "../decomp.h"

/* The C library's mbstowcs: converts to wide characters, or only counts them when dest is NULL. */
GAME_FN(0x5c4d3b, CDECLCALL, uint32_t, String_Mbstowcs, (uint16_t *dest, const uint8_t *src, uint32_t count)) {
    if (dest == NULL) {
        if (Locale_CtypeId == 0) {
            return CALL(Crt_StrLen, src);
        }
        uint32_t written = WIN32(MultiByteToWideChar, Locale_CodePage, 9, src, -1, 0, 0);
        if (written != 0) {
            return written - 1;
        }
    } else {
        if (count == 0) {
            return 0;
        }
        if (Locale_CtypeId == 0) {
            uint32_t i = 0;
            do {
                *dest = (uint16_t)src[i];
                if (src[i] == 0) {
                    return i;
                }
                i++;
                dest++;
            } while (i < count);
            return i;
        }
        uint32_t written = WIN32(MultiByteToWideChar, Locale_CodePage, 9, src, -1, dest, count);
        if (written != 0) {
            return written - 1;
        }
        /* the buffer is too small: find how many bytes fit and convert only those */
        if (WIN32(GetLastError) == 0x7a) {
            const uint8_t *end = src;
            uint32_t room = count - 1;
            while (*end != 0) {
                if (((uint8_t *)Ctype_Table)[(uint32_t)*end * 2 + 1] & 0x80) {
                    end++;
                }
                end++;
                if (room-- == 0) {
                    break;
                }
            }
            written = WIN32(MultiByteToWideChar, Locale_CodePage, 1, src, (uint32_t)(end - src), dest, count);
            if (written != 0) {
                return written;
            }
        }
    }
    uint32_t *error = (uint32_t *)CALL(Crt_GetErrnoPtr);
    *error = 0x2a;
    return 0xffffffff;
}
