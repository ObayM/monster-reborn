#include "../decomp.h"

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
