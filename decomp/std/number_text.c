/* Numbers to strings, padding strings */
#include "../types/std.h"

/* appends/assigns the decimal text of a signed 64-bit integer (lo, hi) into a string object */
GAME_FN(0x560890, CDECLCALL, void, Int64_ToString, (uint32_t lo, uint32_t hi, uint32_t *str)) {
    uint32_t digit_text[4];
    uint32_t sign_text[4];
    uint32_t npos = String_NoPosition;
    uint32_t neg;
    uint32_t len, cut;
    uint8_t *text;

    if (lo == 0 && hi == 0) {
        const uint8_t *zero_text = (const uint8_t *)ADDR(Int64_ZeroText);
        uint32_t zero_len = 0, i;
        while (zero_text[zero_len]) zero_len++;
        if ((uint8_t)CALL(String_Reserve, str, zero_len, 1) != 0) {
            uint8_t *out = (uint8_t *)str[1];
            for (i = 0; i < zero_len; i++) out[i] = zero_text[i];
            str[2] = zero_len;
            ((uint8_t *)str[1])[zero_len] = 0;
        }
        return;
    }

    if ((int32_t)hi < 0) {
        uint32_t borrow = (lo != 0);
        lo = (uint32_t)(0 - lo);
        hi = (uint32_t)(0 - (hi + borrow));
        neg = 1;
    } else {
        neg = 0;
    }

    /* if the buffer is shared, give the string its own copy before touching it */
    text = (uint8_t *)str[1];
    if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t own = 0;
        CALL(String_Tidy, str, 1);
        while (text[own]) own++;
        CALL(String_AssignN, str, text, own);
    }

    /* empty the string, keeping its buffer */
    len = str[2];
    cut = npos;
    if (len < cut) cut = len;
    if (cut != 0) {
        uint8_t *start = (uint8_t *)str[1];
        uint32_t rest;
        CALL(Mem_MoveBytes, start, start + cut, len - cut);
        rest = str[2] - cut;
        if ((uint8_t)CALL(String_Reserve, str, rest, 0) != 0) {
            CALL(String_SetLength, str, rest);
        }
    }

    while ((lo | hi) != 0) {
        uint32_t digit = CALL(Crt_ModuloI64, lo, hi, 10, 0);
        uint32_t piece = CALL(String_Prepend, digit_text, digit + 0x30, str);
        CALL(String_AssignSub, str, piece, 0, String_NoPosition);
        CALL(String_Tidy, digit_text, 1);
        uint64_t quotient = GCALL_(guest_call64, CONV_STD, AT_Crt_DivideI64, lo, hi, 10, 0);
        lo = (uint32_t)quotient;
        hi = (uint32_t)(quotient >> 32);
    }

    if (neg & 0xff) {
        uint32_t piece = CALL(String_Prepend, sign_text, 0x2d, str);
        uint8_t *tail;
        CALL(String_AssignSub, str, piece, 0, String_NoPosition);
        tail = (uint8_t *)sign_text[1];
        if (tail != 0) {
            uint8_t *block = tail - 1;
            uint8_t users = *block;
            if (users != 0 && users != 0xff) {
                *block = (uint8_t)(users - 1);
                return;
            }
            CALL(Mem_Free, block);
        }
    }
}

/* pads or trims the decimal text of a 64-bit integer to exactly width characters */
GAME_FN(0x560aa0, CDECLCALL, void, Int64_ToStringPadded, (uint32_t lo, uint32_t hi, uint32_t str, int32_t width)) {
    uint32_t *pad = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t *scratch = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t len;

    CALL(Int64_ToString, lo, hi, str);
    len = FIELD(int32_t, str, 8);
    if (len < width) {
        int32_t n;
        /* the pad string starts out as a copy of str's allocator byte */
        ((uint8_t *)pad)[0] = (uint8_t)str;
        CALL(String_Tidy, pad, 0);
        n = width - len;
        do {
            uint32_t idx;
            if ((uint32_t)(String_NoPosition - pad[2]) < 2) {
                CALL(String_ThrowLengthError);
            }
            idx = pad[2] + 1;
            if ((uint8_t)CALL(String_Reserve, pad, idx, 0) != 0) {
                *(uint8_t *)(pad[1] + pad[2]) = '0';
                CALL(String_SetLength, pad, idx);
            }
            n--;
        } while (n != 0);
        {
            uint32_t piece = CALL(String_Concat, scratch, pad, str);
            CALL(String_AssignSub, str, piece, 0, String_NoPosition);
        }
        {
            uint32_t text = scratch[1];
            if (text != 0) {
                uint8_t users = *(uint8_t *)(text - 1);
                if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
                else *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            }
        }
        {
            uint32_t text = pad[1];
            if (text != 0) {
                uint8_t users = *(uint8_t *)(text - 1);
                if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
                else *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            }
        }
        return;
    }
    if (len <= width) {
        return;
    }
    {
        uint32_t piece = CALL(String_Substr, str, scratch, (uint32_t)(len - width), (uint32_t)width);
        CALL(String_AssignSub, str, piece, 0, String_NoPosition);
    }
    {
        uint32_t text = scratch[1];
        if (text != 0) {
            uint8_t users = *(uint8_t *)(text - 1);
            if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
            else *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* builds a string that is the given character followed by the text of src */
GAME_FN(0x560c30, CDECLCALL, String *, String_Prepend, (String *out, uint32_t ch, String *src)) {
    String copy;
    copy.alloc = (uint8_t)ch;
    copy.text = NULL;
    copy.length = 0;
    copy.room = 0;
    CALL(String_AssignFill, &copy, 1, ch);

    uint32_t count = 0xffffffff;
    if (src->length < 0xffffffffu) {
        count = src->length;
    }
    if (0xffffffffu - copy.length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        uint32_t newLen = copy.length + count;
        if ((uint8_t)CALL(String_Reserve, &copy, newLen, 0) != 0) {
            const uint8_t *from = (const uint8_t *)String_Text(src);
            uint8_t *to = (uint8_t *)copy.text + copy.length;
            uint32_t i;
            for (i = count >> 2; i != 0; i--) {
                *(uint32_t *)to = *(const uint32_t *)from;
                from += 4;
                to += 4;
            }
            for (i = count & 3; i != 0; i--) {
                *to++ = *from++;
            }
            copy.length = newLen;
            copy.text[newLen] = 0;
        }
    }

    out->alloc = copy.alloc;
    out->text = NULL;
    out->length = 0;
    out->room = 0;
    CALL(String_AssignSub, out, &copy, 0, String_NoPosition);
    if (copy.text != NULL) {
        uint8_t users = copy.text[-1];
        if (users != 0 && users != 0xff) {
            copy.text[-1] = (uint8_t)(users - 1);
            return out;
        }
        CALL(Mem_Free, copy.text - 1);
    }
    return out;
}

/* std::string::assign(count, ch): fill with count copies of ch, reusing or replacing storage */
GAME_FN(0x560d60, THISCALL, String *, String_AssignFill, (String *self, uint32_t count, int32_t chArg)) {
    uint8_t fillByte = (uint8_t)chArg;
    int needAlloc = 1;

    if (count == 0xffffffff) {
        CALL(String_ThrowLengthError);
        CALL(String_ThrowLengthError);
    } else if (count > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *text = (uint8_t *)self->text;
    if (text == NULL || text[-1] == 0 || text[-1] == 0xff) {
        if (count == 0) {
            CALL(String_Tidy, self, 1);
            return self;
        }
        uint32_t room = self->room;
        if (room <= 0x1f && count <= room) {
            needAlloc = 0;
        } else {
            CALL(String_Tidy, self, 1);
        }
    } else {
        if (count == 0) {
            text[-1] = (uint8_t)(text[-1] - 1);
            String_Reset(self);
            return self;
        }
    }
    if (needAlloc) {
        CALL(String_Grow, self, count);
    }

    text = (uint8_t *)self->text;
    uint32_t word = (uint32_t)fillByte | ((uint32_t)fillByte << 8);
    word = word | (word << 16);

    uint32_t dst = (uint32_t)(uintptr_t)text;
    for (uint32_t i = count >> 2; i != 0; i--) {
        *(volatile uint32_t *)(uintptr_t)dst = word;
        dst += 4;
    }
    for (uint32_t i = count & 3; i != 0; i--) {
        *(volatile uint8_t *)(uintptr_t)dst = fillByte;
        dst += 1;
    }

    uint32_t bufAddr = (uint32_t)(uintptr_t)self->text;
    self->length = count;
    *(volatile uint8_t *)(uintptr_t)(bufAddr + count) = 0;
    return self;
}

GAME_EMPTY_INIT(0x560e20, String_StaticInit)
