#include "../decomp.h"

/* handles mode-dependent state updates on the object pointed to by param_1 */
GAME_FN(0x58e1f0, CDECLCALL, uint16_t, sub_58e1f0, (uint8_t *param_1)) {
    if ((param_1[4] & 4) != 0) {
        return 0;
    }

    uint8_t mode = GAME_VAR(uint8_t, Ask_RunStep);

    if (mode == 0x7e) {
        uint32_t bit = GAME_VAR(uint8_t, Duel_Phase) & 1u;
        uint32_t word = *(uint16_t *)(param_1 + (4u - bit) * 2u);
        CALL(Player_Draw, 1u - bit, word);
        CALL(Trigger_Release);
        return 0x7d;
    }

    if (mode == 0x7f) {
        CALL(Trigger_Hold);
        uint32_t bit = GAME_VAR(uint8_t, Duel_Phase) & 1u;
        uint32_t word = *(uint16_t *)(param_1 + 6u + bit * 2u);
        CALL(Player_Draw, bit, word);
        return 0x7e;
    }

    if (mode == 0x80) {
        for (uint32_t ebp = 0; ebp < 2; ebp++) {
            uint32_t bit = GAME_VAR(uint8_t, Duel_Phase) & 1u;
            uint32_t esi = bit ^ ebp;
            volatile uint8_t *table = (volatile uint8_t *)(Player_HandCount + esi * 0xD44u);

            uint8_t first = *table;
            *(uint16_t *)(param_1 + 6u + esi * 2u) = (uint16_t)first;

            uint32_t count = *table;
            int32_t i = (int32_t)count - 1;
            while (i >= 0) {
                uint32_t arg3 = ((param_1[2] & 1u) != esi) ? 1u : 0u;
                CALL(Hand_Discard, esi, (uint32_t)i, arg3);
                i--;
            }
        }
        return 0x7f;
    }

    return 0;
}
