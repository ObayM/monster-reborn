#include "../decomp.h"

/* checks a word-array object against an orientation/state record; returns 0, 1, or 2 */
GAME_FN(0x582590, CDECLCALL, uint32_t, sub_582590, (uint32_t param_1, uint32_t param_2)) {
    if (param_2 != 0) {
        uint32_t r = CALL(Effect_TargetsMonster, param_2);
        if (r != 0) {
            uint16_t w2 = *(const uint16_t *)(param_2 + 2);
            uint16_t side = (uint16_t)(*(const uint8_t *)(param_1 + 2) & 1);
            uint16_t bits = (uint16_t)(((w2 >> 14) & 1) ^ (w2 & 1));
            if (bits != side) {
                uint32_t low = *(const uint16_t *)param_2;
                if (CALL(Card_IsMonster, low) == 0) {
                    uint32_t r1 = CALL(Effect_GetTarget, param_2, 0);
                    uint8_t side8 = (uint8_t)(*(const uint8_t *)(param_1 + 2) & 1);
                    if ((uint8_t)r1 == side8) {
                        uint32_t r2 = CALL(Effect_GetTarget, param_2, 0);
                        uint8_t ah = (uint8_t)((r2 >> 8) & 0xff);
                        if (ah <= 4) {
                            int32_t i;
                            for (i = 0; i < 5; i++) {
                                uint32_t s = *(const uint8_t *)(param_1 + 2) & 1u;
                                if (CALL(Place_CanBeTargeted, s, (uint32_t)i) != 0) {
                                    s = *(const uint8_t *)(param_1 + 2) & 1u;
                                    if (CALL(Check_582520, param_2, s, (uint32_t)i) != 0) {
                                        return 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    {
        uint16_t w = *(const uint16_t *)(param_1 + 2);
        if ((w & 0xfc0) == 0x480) {
            uint16_t bit = (uint16_t)(w & 1);
            uint16_t b10 = *(const uint8_t *)(param_1 + 0x10);
            if (b10 != bit) {
                uint16_t b12 = *(const uint8_t *)(param_1 + 0x12);
                if (b12 == bit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
