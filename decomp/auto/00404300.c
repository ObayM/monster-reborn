#include "../types/std.h"

/* operator+(const string&, const char*): builds a temp copy of src, appends str, copy-constructs the result into dst, releases the temp */
GAME_FN(0x404300, CDECLCALL, uint32_t, String_ConcatCStr, (String *dst, String *src, const char *str)) {
    String temp;        /* a copy of src: refcount byte, text, length, room */
    uint32_t addLen, newLen;
    const char *end;

    temp.alloc = src->alloc;
    String_Reset(&temp);
    CALL(String_AssignSub, &temp, src, 0, String_NoPosition);

    end = str;
    while (*end) end++;
    addLen = (uint32_t)(end - str);
    if (0xffffffffu - temp.length <= addLen) {
        CALL(String_ThrowLengthError);
    }
    if (addLen > 0) {
        newLen = temp.length + addLen;
        if ((uint8_t)CALL(String_Reserve, &temp, newLen, 0)) {
            char *tail = temp.text + temp.length;
            uint32_t i;
            for (i = 0; i < addLen; i++) tail[i] = str[i];
            temp.length = newLen;
            temp.text[newLen] = 0;
        }
    }

    dst->alloc = temp.alloc;
    String_Reset(dst);
    CALL(String_AssignSub, dst, &temp, 0, String_NoPosition);

    if (temp.text != 0) {
        uint8_t *users = (uint8_t *)temp.text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = (uint8_t)(count - 1);
            return (uint32_t)dst;
        }
        CALL(Mem_Free, users);
    }
    return (uint32_t)dst;
}
