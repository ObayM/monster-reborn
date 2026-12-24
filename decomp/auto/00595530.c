#include "../decomp.h"

/* state machine step: dispatches on a global mode byte and an object state word, calling one of two handlers */
GAME_FN(0x595530, CDECLCALL, uint32_t, sub_595530, (uint32_t param_1, uint32_t param_2)) {
    uint8_t mode = GAME_VAR(uint8_t, 0xa55c8e);
    uint16_t state;

    if (mode != 0) {
        if (mode == 0x0a) {
            uint32_t bits = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
            uint32_t shift = *(uint8_t *)((uint8_t *)param_1 + 2) & 1;
            if (((bits >> shift) & 1) != 0) {
                GAME_VAR(uint16_t, 0xa558b4) = 2;
            } else {
                CALL_CDECL(0x5bf800, 0x109);
                CALL_CDECL(0x5bf9a0, 1, 0);
                mode = GAME_VAR(uint8_t, 0xa55c8e);
            }
            uint8_t al = (uint8_t)(mode + 1);
            al ^= mode;
            GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)al;
            return 0;
        }
        if (mode == 0x0b) {
            uint16_t w = GAME_VAR(uint16_t, 0xa558b4);
            w = (uint16_t)(w + 1);
            *(uint16_t *)((uint8_t *)param_1 + 8) = w;
            GAME_VAR(uint16_t, 0xa55c8e) &= 0xff00;
        }
    } else {
        uint32_t r = CALL_CDECL(0x582590, param_1, param_2, 0);
        uint32_t r_is2 = (r == 2) ? 1 : 0;
        uint16_t w2 = *(uint16_t *)((uint8_t *)param_1 + 2);
        uint32_t flag = 0;
        if ((w2 & 0xfc0) == 0x480) {
            uint32_t bit = w2 & 1;
            if ((uint32_t)*(uint8_t *)((uint8_t *)param_1 + 0x10) != bit &&
                (uint32_t)*(uint8_t *)((uint8_t *)param_1 + 0x12) == bit) {
                if (CALL_CDECL(0x59dca0, param_1) != 0)
                    flag = 1;
            }
        }
        if (r_is2) {
            if (flag) {
                uint16_t cur = GAME_VAR(uint16_t, 0xa55c8e);
                GAME_VAR(uint16_t, 0xa55c8e) = (uint16_t)((cur & 0xff0a) | 0x0a);
                return 0;
            }
            *(uint16_t *)((uint8_t *)param_1 + 8) = 1;
        } else {
            *(uint16_t *)((uint8_t *)param_1 + 8) = 2;
        }
    }

    state = *(uint16_t *)((uint8_t *)param_1 + 8);
    if (state == 1)
        return CALL_CDECL(0x595360, param_1, param_2);
    if (state == 2)
        return CALL_CDECL(0x596910, param_1, param_2);
    return 1;
}
