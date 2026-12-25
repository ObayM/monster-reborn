#include "../types/std.h"

/* copy-constructs a refcounted string into out using allocator byte from src, appending src's text */
GAME_FN(0x40eed0, CDECLCALL, uint32_t, String_Concat, (String *out, String *alloc, uint32_t *src)) {
    String str;
    str.alloc = alloc->alloc;
    String_Reset(&str);
    CALL(String_AssignSub, &str, alloc, 0, String_NoPosition);
    uint32_t count = src[2];
    if (count >= ~str.length) {
        CALL(String_ThrowLengthError);
    }
    if (count > 0) {
        uint32_t newlen = str.length + count;
        if ((uint8_t)CALL(String_Reserve, &str, newlen, 0) != 0) {
            const char *text = (const char *)src[1];
            char *dest;
            uint32_t i;
            if (!text) text = (const char *)ADDR(String_Empty);
            dest = str.text + str.length;
            for (i = 0; i < count; i++) dest[i] = text[i];
            str.length = newlen;
            str.text[newlen] = 0;
        }
    }
    out->alloc = str.alloc;
    String_Reset(out);
    CALL(String_AssignSub, out, &str, 0, String_NoPosition);
    uint8_t *p = str.text;
    if (p) {
        uint8_t users = p[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(users - 1);
        }
    }
    return (uint32_t)out;
}
