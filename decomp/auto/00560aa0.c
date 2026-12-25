#include "../decomp.h"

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
