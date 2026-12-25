#include "../decomp.h"

/* A std::string built by hand on the stack: the header's low byte is str's address,
 * the rest of it is whatever the caller's frame held there. */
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

/* Gives a letter's string the font, size, weight and color of the text at this point, then sets mode 4. */
GAME_FN(0x564690, THISCALL, uint32_t, Text_ApplyStyle,
        (uint8_t *self, uint8_t *target, uint8_t *src, const char *str)) {
    uint32_t entry_header = ORIG_STACK(uint32_t, 0x14);
    TmpString copy;
    uint32_t length = 0;
    uint32_t i;
    uint32_t last_value;

    while (str[length] != '\0')
        length++;

    copy.header = (entry_header & 0xffffff00u) | ((uint32_t)(uintptr_t)str & 0xffu);
    copy.buf = NULL;
    copy.len = 0;
    copy.cap = 0;

    if ((CALL(String_Reserve, &copy, length, 1) & 0xffu) != 0) {
        uint8_t *dst = (uint8_t *)copy.buf;
        const uint8_t *s = (const uint8_t *)str;
        for (i = 0; i < length; i++)
            dst[i] = s[i];
        copy.len = length;
        dst[length] = '\0';
    }

    CALL(String_Assign, target, &copy);

    if (copy.buf != NULL) {
        uint8_t *users = (uint8_t *)copy.buf;
        uint8_t uses = users[-1];
        if (uses == 0 || uses == 0xff)
            CALL(Mem_Free, (uint32_t)(uintptr_t)(users - 1));
        else
            users[-1] = (uint8_t)(uses - 1);
    }
    copy.buf = NULL;
    copy.len = 0;
    copy.cap = 0;

    CALL(Font_SetWeight, target, FIELD(uint8_t, src, 0x58) != 0 ? 700u : 400u);

    last_value = FIELD(uint32_t, src, 0x20);
    CALL(Font_SetHeight, target, last_value);
    CALL(Font_SetFaceByIndex, target, FIELD(uint32_t, src, 0x1c));

    if (FIELD(uint8_t, self, 0x380) == 0) {
        CALL(Font_SetColor, target, FIELD(uint32_t, src, 0x24));
        last_value = FIELD(uint32_t, src, 0x14);
        CALL(Font_SetShadowColor, target, last_value);
    } else {
        CALL(Font_SetColor, target, FIELD(uint32_t, self, 0x384));
        CALL(Font_SetShadowColor, target, FIELD(uint32_t, self, 0x388));
    }

    /* the original keeps one register alive across these calls, so the high bytes of
     * each argument come from the value before it, or from the callee's return */
    uint32_t italic_arg = (last_value & 0xffffff00u) | (uint32_t)FIELD(uint8_t, src, 0x59);
    uint32_t italic_ret = CALL(Font_SetItalic, target, italic_arg);
    uint32_t underline_arg = (italic_ret & 0xffffff00u) | (uint32_t)FIELD(uint8_t, src, 0x5a);
    CALL(Font_SetUnderline, target, underline_arg);
    uint32_t strikeout_arg = ((uint32_t)(uintptr_t)target & 0xffffff00u) | (uint32_t)FIELD(uint8_t, src, 0x5b);
    CALL(Font_SetStrikeout, target, strikeout_arg);

    return CALL(Font_SetQuality, target, 4);
}
