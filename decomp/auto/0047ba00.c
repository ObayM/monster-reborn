#include "../types/std.h"

/* memcpy as the original does it, four bytes at a time and then the rest */
static void Text_Copy(uint8_t *to, uint8_t *from, uint32_t length) {
    for (uint32_t n = length >> 2; n != 0; n--) {
        uint32_t word = *(uint32_t *)from;
        *(uint32_t *)to = word;
        from += 4;
        to += 4;
    }
    for (uint32_t n = length & 3; n != 0; n--) {
        uint8_t byte = *from;
        *to = byte;
        from++;
        to++;
    }
}

/* String::assign with the string passed by value: (alloc, text, length, room), let go of at the end */
GAME_FN(0x47ba00, THISCALL, void, JapaneseText_SetHangingChars,
        (uint8_t *self, uint32_t alloc, char *text, uint32_t length, uint32_t room)) {
    uint32_t limit = String_NoPosition;
    uint32_t count = limit < length ? limit : length;
    String *chars = (String *)(self + 0x364);

    if (chars == (String *)STACK_ARGS(uint32_t, 0)) {
        /* assigning to itself: erase what is after count, then nothing before it */
        if (chars->length < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, chars);
        uint32_t rest = chars->length - count;
        uint32_t cut = limit;
        if (rest < cut)
            cut = rest;
        if (cut != 0) {
            char *at = chars->text + count;
            CALL(Mem_MoveBytes, at, at + cut, rest - cut);
            uint32_t shorter = chars->length - cut;
            if ((uint8_t)CALL(String_Reserve, chars, shorter, 0))
                CALL(String_SetLength, chars, shorter);
        }
        CALL(String_Erase, chars, 0, 0);
    } else if (count != 0 && count == length
               && (uint8_t)(text ? text : (char *)ADDR(String_Empty))[-1] < 0xfe) {
        /* share the text */
        CALL(String_Tidy, chars, 1);
        char *shared = text ? text : (char *)ADDR(String_Empty);
        chars->text = shared;
        chars->length = length;
        chars->room = room;
        shared[-1]++;
    } else if ((uint8_t)CALL(String_Reserve, chars, count, 1)) {
        uint8_t *from = text ? (uint8_t *)text : (uint8_t *)ADDR(String_Empty);
        Text_Copy((uint8_t *)chars->text, from, count);
        CALL(String_SetLength, chars, count);
    }

    if (text) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}
