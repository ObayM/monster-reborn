#include "../decomp.h"

/* operator+(const string&, const char*): builds a temp copy of src, appends str, copy-constructs the result into dst, releases the temp */
GAME_FN(0x404300, CDECLCALL, uint32_t, String_ConcatCStr, (uint8_t *dst, uint8_t *src, const char *str)) {
    uint32_t temp[4];   /* a String: refcount byte, text, length, room */
    uint32_t addLen, newLen;
    const char *p;

    FIELD(uint8_t, temp, 0) = *src;
    temp[1] = 0;
    temp[2] = 0;
    temp[3] = 0;
    CALL(String_AssignSub, temp, src, 0, String_NoPosition);

    p = str;
    while (*p) p++;
    addLen = (uint32_t)(p - str);
    if (0xffffffffu - temp[2] <= addLen) {
        CALL(String_ThrowLengthError);
    }
    if (addLen > 0) {
        newLen = temp[2] + addLen;
        if ((uint8_t)CALL(String_Reserve, temp, newLen, 0)) {
            uint8_t *d = (uint8_t *)(temp[1] + temp[2]);
            uint32_t i;
            for (i = 0; i < addLen; i++) d[i] = (uint8_t)str[i];
            temp[2] = newLen;
            FIELD(uint8_t, (uint8_t *)temp[1], newLen) = 0;
        }
    }
    FIELD(uint8_t, dst, 0) = FIELD(uint8_t, temp, 0);
    FIELD(uint32_t, dst, 4) = 0;
    FIELD(uint32_t, dst, 8) = 0;
    FIELD(uint32_t, dst, 0xc) = 0;
    CALL(String_AssignSub, dst, temp, 0, String_NoPosition);

    if (temp[1] != 0) {
        uint8_t *users = (uint8_t *)(temp[1] - 1);
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = (uint8_t)(count - 1);
            return (uint32_t)dst;
        }
        CALL(Mem_Free, users);
    }
    return (uint32_t)dst;
}
