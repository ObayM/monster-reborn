#include "../decomp.h"

typedef struct StrBuf16_449e40 {
    uint32_t flags;     /* 0x00 low byte is (uint8_t)str; upper 3 bytes are unwritten stack padding (zero) */
    char *data;         /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} StrBuf16_449e40;
_Static_assert(offsetof(StrBuf16_449e40, flags) == 0 &&
               offsetof(StrBuf16_449e40, data) == 4 &&
               offsetof(StrBuf16_449e40, len) == 8 &&
               offsetof(StrBuf16_449e40, cap) == 0xc &&
               sizeof(StrBuf16_449e40) == 0x10, "StrBuf16_449e40");

/* Build a temporary ref-counted string from str and pass it to the global object at 0x5f3248. */
GAME_FN(0x449e40, CDECLCALL, uint32_t, StrBuf_BuildAndForward_449e40, (char *str)) {
    StrBuf16_449e40 local;
    uint32_t len;
    uint32_t result;

    local.flags = (uint32_t)(uint8_t)(uint32_t)str;

    len = 0;
    while (str[len] != '\0') {
        len++;
    }

    local.data = (char *)0;
    local.len = 0;
    local.cap = 0;

    if ((CALL_THIS(0x402980, &local, len, 1) & 0xFF) != 0) {
        char *dst = local.data;
        const char *src = str;
        uint32_t i;

        for (i = len >> 2; i != 0; i--) {
            *(uint32_t *)dst = *(const uint32_t *)src;
            src += 4;
            dst += 4;
        }
        for (i = len & 3; i != 0; i--) {
            *dst = *src;
            src++;
            dst++;
        }

        {
            char *p = local.data;
            local.len = len;
            p[len] = '\0';
        }
    }

    result = CALL_THIS(0x44ac10, GAME_VAR(uint32_t, 0x5f3248), &local);

    if (local.data != (char *)0) {
        uint8_t ref = ((uint8_t *)local.data)[-1];
        if (ref != 0 && ref != 0xFF) {
            ((uint8_t *)local.data)[-1] = (uint8_t)(ref - 1);
            return result;
        }
        CALL_CDECL(0x54a2d0, (uint8_t *)local.data - 1);
    }

    return result;
}
