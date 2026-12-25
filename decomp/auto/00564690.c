#include "../decomp.h"

/* Copies string and style properties to target, then sets mode 4. */
typedef struct TmpString {
    uint32_t header; /* 0x00 */
    char    *buf;    /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t cap;    /* 0x0c */
} TmpString;
_Static_assert(offsetof(TmpString, header) == 0x00 &&
               offsetof(TmpString, buf) == 0x04 &&
               offsetof(TmpString, len) == 0x08 &&
               offsetof(TmpString, cap) == 0x0c, "TmpString");

/* Gives a letter's string the font, size, weight and color of the text at this point. */
GAME_FN(0x564690, THISCALL, uint32_t, Text_ApplyStyle,
        (uint8_t *self, uint8_t *target, uint8_t *src, const char *str)) {
    uint32_t entry_header = ORIG_STACK(uint32_t, 0x14);
    TmpString local;
    uint32_t len = 0;
    uint32_t i;
    uint32_t edx_val;

    while (str[len] != '\0')
        len++;

    local.header = (entry_header & 0xffffff00u) | ((uint32_t)(uintptr_t)str & 0xffu);
    local.buf = NULL;
    local.len = 0;
    local.cap = 0;

    if ((CALL(String_Reserve, &local, len, 1) & 0xffu) != 0) {
        uint8_t *dst = (uint8_t *)local.buf;
        const uint8_t *s = (const uint8_t *)str;
        for (i = 0; i < len; i++)
            dst[i] = s[i];
        local.len = len;
        dst[len] = '\0';
    }

    CALL(String_Assign, target, &local);

    if (local.buf != NULL) {
        uint8_t *b = (uint8_t *)local.buf;
        uint8_t c = b[-1];
        if (c == 0 || c == 0xff)
            CALL(Mem_Free, (uint32_t)(uintptr_t)(b - 1));
        else
            b[-1] = (uint8_t)(c - 1);
    }
    local.buf = NULL;
    local.len = 0;
    local.cap = 0;

    CALL(Font_SetWeight, target, FIELD(uint8_t, src, 0x58) != 0 ? 700u : 400u);

    edx_val = FIELD(uint32_t, src, 0x20);
    CALL(Font_SetHeight, target, edx_val);
    CALL(Font_SetFaceByIndex, target, FIELD(uint32_t, src, 0x1c));

    if (FIELD(uint8_t, self, 0x380) == 0) {
        CALL(Font_SetColor, target, FIELD(uint32_t, src, 0x24));
        edx_val = FIELD(uint32_t, src, 0x14);
        CALL(Font_SetShadowColor, target, edx_val);
    } else {
        CALL(Font_SetColor, target, FIELD(uint32_t, self, 0x384));
        CALL(Font_SetShadowColor, target, FIELD(uint32_t, self, 0x388));
    }

    {
        uint32_t arg7 = (edx_val & 0xffffff00u) | (uint32_t)FIELD(uint8_t, src, 0x59);
        uint32_t ret7 = CALL(Font_SetItalic, target, arg7);
        uint32_t arg8 = (ret7 & 0xffffff00u) | (uint32_t)FIELD(uint8_t, src, 0x5a);
        CALL(Font_SetUnderline, target, arg8);
        {
            uint32_t arg9 = ((uint32_t)(uintptr_t)target & 0xffffff00u) |
                            (uint32_t)FIELD(uint8_t, src, 0x5b);
            CALL(Font_SetStrikeout, target, arg9);
        }
    }

    return CALL(Font_SetQuality, target, 4);
}
