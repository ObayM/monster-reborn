#include "../decomp.h"

/* std::string-style assign(const string &str, pos, n) with refcounted buffer (MSVC6) */
GAME_FN(0x403f40, THISCALL, uint32_t, String_AssignSub, (uint32_t self, uint32_t str, uint32_t pos, uint32_t n)) {
    uint32_t count, length;
    if (FIELD(uint32_t, str, 8) < pos) {
        CALL(String_ThrowOutOfRange);
    }
    count = FIELD(uint32_t, str, 8) - pos;
    if (n < count) count = n;

    if (self == str) {
        uint32_t end, tail, k, p, new_length;
        uint32_t npos = String_NoPosition;
        end = count + pos;
        if (FIELD(uint32_t, self, 8) < end) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        tail = FIELD(uint32_t, self, 8) - end;
        k = npos;
        if (tail < k) k = tail;
        if (k != 0) {
            p = FIELD(uint32_t, self, 4) + end;
            CALL(Mem_MoveBytes, p, p + k, tail - k);
            new_length = FIELD(uint32_t, self, 8) - k;
            if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
                FIELD(uint32_t, self, 8) = new_length;
                FIELD(uint8_t, FIELD(uint32_t, self, 4), new_length) = 0;
            }
        }
        k = pos;
        CALL(Str_Unshare, self);
        length = FIELD(uint32_t, self, 8);
        if (length < pos) k = length;
        if (k == 0) return self;
        p = FIELD(uint32_t, self, 4);
        CALL(Mem_MoveBytes, p, p + k, length - k);
        new_length = FIELD(uint32_t, self, 8) - k;
        if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
            CALL(String_SetLength, self, new_length);
        }
        return self;
    }

    if (count != 0 && count == FIELD(uint32_t, str, 8)) {
        uint32_t src = FIELD(uint32_t, str, 4);
        uint32_t dst;
        if (src == 0) src = ADDR(String_Empty);
        if (FIELD(uint8_t, src, (uint32_t)-1) < 0xfe) {
            dst = FIELD(uint32_t, self, 4);
            if (dst != 0) {
                uint8_t users = FIELD(uint8_t, dst, (uint32_t)-1);
                if (users == 0 || users == 0xff) {
                    CALL(Mem_Free, dst - 1);
                } else {
                    FIELD(uint8_t, dst, (uint32_t)-1) = (uint8_t)(users - 1);
                }
            }
            FIELD(uint32_t, self, 4) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 0xc) = 0;
            src = FIELD(uint32_t, str, 4);
            if (src == 0) src = ADDR(String_Empty);
            FIELD(uint32_t, self, 4) = src;
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, str, 8);
            FIELD(uint32_t, self, 0xc) = FIELD(uint32_t, str, 0xc);
            FIELD(uint8_t, src, (uint32_t)-1) = (uint8_t)(FIELD(uint8_t, src, (uint32_t)-1) + 1);
            return self;
        }
    }

    if ((uint32_t)CALL(String_MaxSize) < count) {
        CALL(String_ThrowLengthError);
    }
    {
        uint32_t text = FIELD(uint32_t, self, 4);
        int shared = 0;
        if (text != 0) {
            uint8_t users = FIELD(uint8_t, text, (uint32_t)-1);
            if (users != 0 && users != 0xff) shared = 1;
        }
        if (!shared) {
            if (count == 0) {
                CALL(String_Tidy, self, 1);
                return self;
            }
            if (!(FIELD(uint32_t, self, 0xc) < 0x20 && count <= FIELD(uint32_t, self, 0xc))) {
                CALL(String_Tidy, self, 1);
                CALL(String_Grow, self, count);
            }
        } else {
            if (count == 0) {
                FIELD(uint8_t, text, (uint32_t)-1) = (uint8_t)(FIELD(uint8_t, text, (uint32_t)-1) - 1);
                CALL(String_Tidy, self, 0);
                return self;
            }
            CALL(String_Grow, self, count);
        }
    }
    {
        uint32_t src = FIELD(uint32_t, str, 4);
        uint32_t dst, i;
        if (src == 0) src = ADDR(String_Empty);
        src += pos;
        dst = FIELD(uint32_t, self, 4);
        for (i = 0; i < count; i++) {
            FIELD(uint8_t, dst, i) = FIELD(uint8_t, src, i);
        }
        FIELD(uint32_t, self, 8) = count;
        FIELD(uint8_t, FIELD(uint32_t, self, 4), count) = 0;
    }
    return self;
}
