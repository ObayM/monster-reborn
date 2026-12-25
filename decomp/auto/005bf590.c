#include "../decomp.h"

/* builds the text of a dialog: fetches it by index or pointer and replaces the markers in it */
typedef struct TmpStr {
    uint8_t alloc;      /* 0x00 */
    char *text;         /* 0x04 */
    uint32_t length;    /* 0x08 */
    uint32_t room;      /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, text) == 4 && offsetof(TmpStr, length) == 8, "TmpStr");

/* the length of a plain text, or of one at a fixed address of the original program */
static uint32_t text_length(uintptr_t text) {
    const char *s = (const char *)text;
    uint32_t length = 0;
    while (s[length] != '\0') length++;
    return length;
}

GAME_FN(0x5bf590, CDECLCALL, uint8_t *, Dialog_FormatText, (uint8_t *out, uint32_t arg)) {
    TmpStr formatted;
    char *source = (char *)arg;
    uint32_t length, pos, i;

    if ((arg & 0xfffe0000) == 0)
        source = (char *)CALL(Dialog_Text, arg);
    if (CALL(Crt_StrNCompare, source, 0x5efd40, 2) == 0)
        source += 2;

    formatted.alloc = (uint8_t)arg;
    CALL(String_Tidy, &formatted, 0);
    length = text_length((uintptr_t)source);
    if ((uint8_t)CALL(String_Reserve, &formatted, length, 1) != 0) {
        char *dest = formatted.text;
        for (i = 0; i < length; i++) dest[i] = source[i];
        CALL(String_SetLength, &formatted, length);
    }

    /* a two-character marker whose second character is a digit stands for the text of that digit */
    pos = String_NoPosition;
    for (;;) {
        pos = CALL(String_RFind, &formatted, 0x5efd3c, pos, text_length(0x5efd3c));
        if (pos == String_NoPosition) break;
        const char *next_char;
        if (formatted.length < pos + 1 || formatted.text == 0) {
            next_char = (const char *)ADDR(String_Empty);
        } else {
            CALL(String_Freeze, &formatted);
            next_char = formatted.text + pos + 1;
        }
        int32_t c = (int32_t)(int8_t)*next_char;
        if (c >= 0x30 && c <= 0x39) {
            char *replacement = GAME_VAR(char *, ADDR(Dialog_DigitStrings) + c * 4);
            CALL(String_Replace, &formatted, pos, 2, replacement, text_length((uintptr_t)replacement));
        }
        pos = pos - (pos != 0);
    }

    /* the other marker becomes <BR>, but only for language 0 and never inside a double-byte character */
    for (;;) {
        pos = CALL(String_RFind, &formatted, 0x5ec804, pos, text_length(0x5ec804));
        if (pos == String_NoPosition) break;
        int replace = 1;
        uint16_t language = (uint16_t)CALL(Language_Get);
        if (language == 0) {
            const char *marker;
            uint32_t len = formatted.length;
            if (len < pos || formatted.text == 0) {
                marker = (const char *)ADDR(String_Empty);
            } else {
                uint8_t users = (uint8_t)formatted.text[-1];
                if (users != 0 && users != 0xff)
                    CALL(String_Reserve, &formatted, len, 0);
                if (formatted.text != 0)
                    formatted.text[-1] = (char)0xff;
                marker = formatted.text + pos;
            }
            const char *begin = formatted.text;
            if (begin == 0) begin = (const char *)ADDR(String_Empty);
            if (CALL(Mbs_ValidateRange, begin, marker) != 0)
                replace = 0;
        }
        if (replace)
            CALL(String_Replace, &formatted, pos, 1, STR(0x5eb5d8, "<BR>"), text_length(STR(0x5eb5d8, "<BR>")));
        pos = pos - (pos != 0);
    }

    out[0] = formatted.alloc;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, &formatted, 0, String_NoPosition);
    if (formatted.text != 0) {
        uint8_t users = (uint8_t)formatted.text[-1];
        if (users != 0 && users != 0xff) {
            formatted.text[-1] = (char)(users - 1);
            return out;
        }
        CALL(Mem_Free, formatted.text - 1);
    }
    return out;
}
