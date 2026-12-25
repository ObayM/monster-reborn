#include "../types/std.h"

/* std::string::assign(str, pos, n) as Visual C++ 6 had it: a whole string shares the other's buffer */
GAME_FN(0x403f40, THISCALL, uint32_t, String_AssignSub, (uint32_t self, uint32_t str, uint32_t pos, uint32_t n)) {
    String *to = (String *)self;
    String *from = (String *)str;
    uint32_t count, length;
    if (from->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    count = from->length - pos;
    if (n < count) count = n;

    if (self == str) {
        uint32_t end, tail, k, p, new_length;
        uint32_t npos = String_NoPosition;
        end = count + pos;
        if (to->length < end) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        tail = to->length - end;
        k = npos;
        if (tail < k) k = tail;
        if (k != 0) {
            p = (uint32_t)to->text + end;
            CALL(Mem_MoveBytes, p, p + k, tail - k);
            new_length = to->length - k;
            if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
                to->length = new_length;
                to->text[new_length] = 0;
            }
        }
        k = pos;
        CALL(Str_Unshare, self);
        length = to->length;
        if (length < pos) k = length;
        if (k == 0) return self;
        p = (uint32_t)to->text;
        CALL(Mem_MoveBytes, p, p + k, length - k);
        new_length = to->length - k;
        if ((uint8_t)CALL(String_Reserve, self, new_length, 0)) {
            CALL(String_SetLength, self, new_length);
        }
        return self;
    }

    if (count != 0 && count == from->length) {
        uint32_t src = (uint32_t)from->text;
        uint32_t dst;
        if (src == 0) src = ADDR(String_Empty);
        if (((uint8_t *)src)[-1] < 0xfe) {
            dst = (uint32_t)to->text;
            if (dst != 0) {
                uint8_t users = ((uint8_t *)dst)[-1];
                if (users == 0 || users == 0xff) {
                    CALL(Mem_Free, dst - 1);
                } else {
                    ((uint8_t *)dst)[-1] = (uint8_t)(users - 1);
                }
            }
            String_Reset(to);
            src = (uint32_t)from->text;
            if (src == 0) src = ADDR(String_Empty);
            to->text = (char *)src;
            to->length = from->length;
            to->room = from->room;
            ((uint8_t *)src)[-1]++;
            return self;
        }
    }

    if ((uint32_t)CALL(String_MaxSize) < count) {
        CALL(String_ThrowLengthError);
    }
    {
        uint32_t text = (uint32_t)to->text;
        int shared = 0;
        if (text != 0) {
            uint8_t users = ((uint8_t *)text)[-1];
            if (users != 0 && users != 0xff) shared = 1;
        }
        if (!shared) {
            if (count == 0) {
                CALL(String_Tidy, self, 1);
                return self;
            }
            if (!(to->room < 0x20 && count <= to->room)) {
                CALL(String_Tidy, self, 1);
                CALL(String_Grow, self, count);
            }
        } else {
            if (count == 0) {
                ((uint8_t *)text)[-1]--;
                CALL(String_Tidy, self, 0);
                return self;
            }
            CALL(String_Grow, self, count);
        }
    }
    {
        uint32_t src = (uint32_t)from->text;
        uint32_t dst, i;
        if (src == 0) src = ADDR(String_Empty);
        src += pos;
        dst = (uint32_t)to->text;
        for (i = 0; i < count; i++) {
            FIELD(uint8_t, dst, i) = FIELD(uint8_t, src, i);
        }
        to->length = count;
        to->text[count] = 0;
    }
    return self;
}
