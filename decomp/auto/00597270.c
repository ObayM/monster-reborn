#include "../decomp.h"

/* runs the card state-machine action for the current global state; returns 1 when handled/successful */
GAME_FN(0x597270, CDECLCALL, uint32_t, Card_RunStateAction_597270, (uint16_t *card, uint32_t param_2)) {
    int32_t outer, inner;
    uint32_t done, sel, r, u, sum, v, expected;

    if (((((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (FIELD(uint8_t, card, 2) & 1)) & 1) != 0) {
        done = 0;
        FIELD(uint16_t, card, 4) &= 0x1fff;
        for (outer = 0; outer < 2; outer++) {
            if (outer == 0)
                sel = 1 - (FIELD(uint8_t, card, 2) & 1);
            else
                sel = FIELD(uint8_t, card, 2) & 1;
            for (inner = 5; inner <= 10; inner++) {
                if (CALL_CDECL(0x59dc50, card, sel, (uint32_t)inner) != 0) {
                    CALL_CDECL(0x592b00, card, sel, (uint32_t)inner);
                    done++;
                    if (done == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (GAME_VAR(uint8_t, 0xa55c8e)) {
    case 0: {
        uint8_t buf[256] = {0};
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL_CDECL(0x583120, card, param_2, 0) == 0)
            return 1;
        CALL_CDECL(0x5bdfc0, buf, 0xa1, 2);
        CALL_CDECL(0x5bf800, buf);
        GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        return 0;
    }
    case 1:
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) == 0) {
            CALL_CDECL(0x5929d0);
            r = CALL_CDECL(0x5aa440, 0xe000e);
            u = GAME_VAR(uint32_t, 0xa55044);
            if (r == 0)
                return 0;
            sum = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
            if (CALL_CDECL(0x59dc50, card, GAME_VAR(uint32_t, 0xa55044), sum) == 0)
                return 0;
            if (CALL_CDECL(0x592b00, card, u, sum) == 0)
                return 0;
            GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        } else {
            GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) - 1);
        }
        return 0;
    case 2:
        GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        return 0;
    case 3:
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) == 0) {
            CALL_CDECL(0x5929d0);
            r = CALL_CDECL(0x5aa440, 0xe000e);
            u = GAME_VAR(uint32_t, 0xa55044);
            if (r != 0) {
                sum = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
                v = CALL_CDECL(0x583440, card, 0);
                expected = ((sum & 0xff) << 8) | (u & 0xff);
                if ((v & 0xffff) != expected) {
                    if (CALL_CDECL(0x59dc50, card, u, sum) != 0) {
                        if (CALL_CDECL(0x592b00, card, u, sum) != 0)
                            return 1;
                    }
                }
            }
        }
        return 0;
    }
    return 0;
}
