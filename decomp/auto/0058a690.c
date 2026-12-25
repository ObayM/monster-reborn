#include "../decomp.h"

/* advances a small state machine keyed off byte Ask_RunStep; returns the next state code in ax */
GAME_FN(0x58a690, CDECLCALL, uint16_t, sub_58a690, (uint8_t *p))
{
    if ((p[4] & 4) != 0)
        return 0;

    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x7d: {
        uint32_t idx = 1;
        uint32_t mask = 0;
        uint32_t g = (uint32_t)GAME_VAR(uint16_t, Question_Result);
        if ((g & 1) == 0) {
            uint32_t b = 0;
            do {
                idx++;
                b++;
            } while ((g & (1u << (b & 31))) == 0);
        }

        int i = 0;
        do {
            uint32_t side;
            if (i == 0)
                side = 1 - (uint32_t)(p[2] & 1);
            else
                side = (uint32_t)(p[2] & 1);

            int k = 0;
            uint8_t *pb = (uint8_t *)Place_Flags + (side & 1) * 0xd44;
            do {
                if ((*(uint32_t *)(pb - 6) & 0xfff) != 0 && (*pb & 2) != 0) {
                    uint32_t r = CALL(Monster_Attribute, side, (uint32_t)k);
                    if ((r & 0xffff) == idx)
                        mask |= 1u << (((side << 4) + (uint32_t)k) & 31);
                }
                k++;
                pb += 0x90;
            } while (k < 5);
            i++;
        } while (i < 2);

        CALL(Field_DestroyBy, (uint32_t)p, mask);
        return 0;
    }
    case 0x7e: {
        uint32_t d = GAME_VAR(uint32_t, Duel_Seats);
        uint32_t x = ((d >> 1) & 3) >> (uint32_t)(p[2] & 1);
        if ((~x & 1) != 0) {
            uint32_t idx = 1;
            uint32_t g = (uint32_t)GAME_VAR(uint16_t, Question_Result);
            if ((g & 1) == 0) {
                uint32_t b = 0;
                do {
                    idx++;
                    b++;
                } while ((g & (1u << (b & 31))) == 0);
            }
            uint32_t v = CALL(Card_AttributeText, idx);
            uint32_t buf = (uint32_t)((uint8_t *)guest_frame() + 0xc);
            CALL(Format_ExpandString, buf, 0x108, v);
            CALL(Dialog_SetText, buf);
        }
        return 0x7d;
    }
    case 0x7f:
        CALL(Question_Attribute, 1 - (uint32_t)(p[2] & 1), 1,
                   (uint32_t)GAME_VAR(uint16_t, Question_Result));
        return 0x7e;
    case 0x80:
        CALL(Question_Attribute, (uint32_t)(p[2] & 1), 2, 0xff);
        return 0x7f;
    default:
        return 0;
    }
}
