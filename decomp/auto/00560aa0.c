#include "../decomp.h"

/* formats into string param3 then pads/truncates it to param4 characters */
GAME_FN(0x560aa0, CDECLCALL, void, StrFormatPad_560aa0, (uint32_t param1, uint32_t param2, uint32_t param3, int32_t param4)) {
    uint32_t *s = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t *t = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t len;

    CALL(Int64_ToString, param1, param2, param3);
    len = FIELD(int32_t, param3, 8);
    if (len < param4) {
        int32_t n;
        ((uint8_t *)s)[0] = (uint8_t)param3;
        CALL(RefString_Release, s, 0);
        n = param4 - len;
        do {
            uint32_t idx;
            if ((uint32_t)(GAME_VAR(uint32_t, 0x5da354) - s[2]) < 2) {
                CALL(Xlen_5c1ad6);
            }
            idx = s[2] + 1;
            if ((uint8_t)CALL(StrBuf_Reserve, s, idx, 0) != 0) {
                *(uint8_t *)(s[1] + s[2]) = 0x30;
                CALL(sub_402960, s, idx);
            }
            n--;
        } while (n != 0);
        {
            uint32_t r = CALL(StrCopyAppend_40eed0, t, s, param3);
            CALL(String_AssignSub, param3, r, 0, GAME_VAR(uint32_t, 0x5da354));
        }
        {
            uint32_t p = t[1];
            if (p != 0) {
                uint8_t c = *(uint8_t *)(p - 1);
                if (c == 0 || c == 0xff) CALL(sub_54a2d0, p - 1);
                else *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
        {
            uint32_t p = s[1];
            if (p != 0) {
                uint8_t c = *(uint8_t *)(p - 1);
                if (c == 0 || c == 0xff) CALL(sub_54a2d0, p - 1);
                else *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
        return;
    }
    if (len <= param4) {
        return;
    }
    {
        uint32_t r = CALL(String_Substr, param3, t, (uint32_t)(len - param4), (uint32_t)param4);
        CALL(String_AssignSub, param3, r, 0, GAME_VAR(uint32_t, 0x5da354));
    }
    {
        uint32_t p = t[1];
        if (p != 0) {
            uint8_t c = *(uint8_t *)(p - 1);
            if (c == 0 || c == 0xff) CALL(sub_54a2d0, p - 1);
            else *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}
