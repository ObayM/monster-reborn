#include "../decomp.h"

typedef struct StrBuf16 {
    uint32_t flags;     /* 0x00 low byte is (uint8_t)path; upper 3 bytes are unwritten stack padding (zero) */
    char *data;         /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} StrBuf16;
_Static_assert(offsetof(StrBuf16, flags) == 0 &&
               offsetof(StrBuf16, data) == 4 &&
               offsetof(StrBuf16, len) == 8 &&
               offsetof(StrBuf16, cap) == 0xc &&
               sizeof(StrBuf16) == 0x10, "StrBuf16");

/* Opens the trunk in the given folder. */
GAME_FN(0x449e40, CDECLCALL, uint32_t, DeckStore_OpenTrunkIn, (char *path)) {
    StrBuf16 text;
    uint32_t len;
    uint32_t result;

    text.flags = (uint32_t)(uint8_t)(uint32_t)path;

    len = 0;
    while (path[len] != '\0')
        len++;

    text.data = NULL;
    text.len = 0;
    text.cap = 0;

    if ((CALL(String_Reserve, &text, len, 1) & 0xff) != 0) {
        char *dst = text.data;
        const char *src = path;
        uint32_t i;

        for (i = len >> 2; i != 0; i--) {
            *(uint32_t *)dst = *(const uint32_t *)src;
            src += 4;
            dst += 4;
        }
        for (i = len & 3; i != 0; i--) {
            *dst++ = *src++;
        }

        text.len = len;
        text.data[len] = '\0';
    }

    result = CALL(DeckStore_OpenTrunk, (uint32_t)DeckStore_Instance, &text);

    if (text.data != NULL) {
        uint8_t ref = ((uint8_t *)text.data)[-1];
        if (ref != 0 && ref != 0xff) {
            ((uint8_t *)text.data)[-1] = (uint8_t)(ref - 1);
            return result;
        }
        CALL(Mem_Free, (uint8_t *)text.data - 1);
    }

    return result;
}
