#include "../types/file_finder.h"

/* lets go of a string's text, the count of users is the byte in front of it */
static inline void DropText(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* assigns the pattern from another string, sharing the source's text when it may be shared (std::string::assign) */
GAME_FN(0x4a5230, THISCALL, void, FileFinder_SetPattern, (FileFinder *self, String *string)) {
    uint32_t source = (uint32_t)string;
    String *pattern = &self->pattern;

    CALL(FileFinder_Close, self);

    uint32_t npos = String_NoPosition;
    uint32_t length = string->length;
    uint32_t count = length;
    if (npos < count)
        count = npos;

    if ((uint32_t)pattern == source) {
        /* assigning to itself only cuts the text down to count */
        if (pattern->length < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, pattern);
        uint32_t tail = pattern->length - count;
        uint32_t drop = npos;
        if (tail < drop)
            drop = tail;
        if (drop != 0) {
            char *at = pattern->text + count;
            CALL(Mem_MoveBytes, at, at + drop, tail - drop);
            uint32_t keep = pattern->length - drop;
            if ((uint8_t)CALL(String_Reserve, pattern, keep, 0) != 0)
                CALL(String_SetLength, pattern, keep);
        }
        CALL(Str_Unshare, pattern);
        return;
    }

    if (count != 0 && count == length) {
        uint8_t *text = (uint8_t *)String_Text(string);
        if (text[-1] < 0xfe) {
            DropText((uint8_t *)pattern->text);
            String_Reset(pattern);
            text = (uint8_t *)String_Text(string);
            pattern->text = (char *)text;
            pattern->length = string->length;
            pattern->room = string->room;
            text[-1]++;
            return;
        }
    }

    if ((uint8_t)CALL(String_Reserve, pattern, count, 1) != 0) {
        const char *from = String_Text(string);
        char *to = pattern->text;
        for (uint32_t i = 0; i < count; i++)
            to[i] = from[i];
        pattern->length = count;
        pattern->text[count] = 0;
    }
}
