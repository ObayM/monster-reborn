#include "../decomp.h"

/* assign the pattern from another string, adopting the source's buffer when it is unshared (std::string::assign) */
GAME_FN(0x4a5230, THISCALL, void, FileFinder_SetPattern, (uint32_t self, uint32_t source)) {
    uint32_t pattern = self + 4;

    CALL(FileFinder_Close, self);

    uint32_t npos = String_NoPosition;
    uint32_t length = FIELD(uint32_t, source, 8);
    uint32_t count = length;
    if (npos < count) count = npos;

    if (pattern == source) {
        if (FIELD(uint32_t, pattern, 8) < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, pattern);
        uint32_t tail = FIELD(uint32_t, pattern, 8) - count;
        uint32_t drop = npos;
        if (tail < drop) drop = tail;
        if (drop != 0) {
            uint32_t text = FIELD(uint32_t, pattern, 4);
            uint32_t left = tail - drop;
            uint32_t dst = count + text;
            CALL(Mem_MoveBytes, dst, dst + drop, left);
            uint32_t keep = FIELD(uint32_t, pattern, 8) - drop;
            if ((uint8_t)CALL(String_Reserve, pattern, keep, 0) != 0) {
                CALL(String_SetLength, pattern, keep);
            }
        }
        CALL(Str_Unshare, pattern);
        return;
    }

    if (count != 0 && count == length) {
        uint32_t text = FIELD(uint32_t, source, 4);
        if (text == 0) text = ADDR(String_Empty);
        if (FIELD(uint8_t, text - 1, 0) < 0xfe) {
            /* the source's buffer may be shared, so release the pattern's own and adopt it */
            uint32_t old = FIELD(uint32_t, pattern, 4);
            if (old != 0) {
                uint8_t users = FIELD(uint8_t, old - 1, 0);
                if (users == 0 || users == 0xff) {
                    CALL(Mem_Free, old - 1);
                } else {
                    FIELD(uint8_t, old - 1, 0) = (uint8_t)(users - 1);
                }
            }
            FIELD(uint32_t, pattern, 4) = 0;
            FIELD(uint32_t, pattern, 8) = 0;
            FIELD(uint32_t, pattern, 0xc) = 0;
            text = FIELD(uint32_t, source, 4);
            if (text == 0) text = ADDR(String_Empty);
            FIELD(uint32_t, pattern, 4) = text;
            FIELD(uint32_t, pattern, 8) = FIELD(uint32_t, source, 8);
            FIELD(uint32_t, pattern, 0xc) = FIELD(uint32_t, source, 0xc);
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(FIELD(uint8_t, text - 1, 0) + 1);
            return;
        }
    }

    if ((uint8_t)CALL(String_Reserve, pattern, count, 1) != 0) {
        uint32_t src = FIELD(uint32_t, source, 4);
        uint32_t dst;
        uint32_t i;
        if (src == 0) src = ADDR(String_Empty);
        dst = FIELD(uint32_t, pattern, 4);
        for (i = 0; i < count; i++) {
            FIELD(uint8_t, dst, i) = FIELD(uint8_t, src, i);
        }
        FIELD(uint32_t, pattern, 8) = count;
        FIELD(uint8_t, FIELD(uint32_t, pattern, 4), count) = 0;
    }
}
