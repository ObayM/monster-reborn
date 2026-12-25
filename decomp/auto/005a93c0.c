#include "../decomp.h"

GAME_FN(0x5a93c0, CDECLCALL, uint32_t, Ask_RandomHandCard, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = param_1 & 1u;
    uint32_t p3z = (param_3 == 0) ? 1u : 0u;
    uint8_t b = ((uint8_t *)&GAME_VAR(uint8_t, Player_HandCount))[0xd44u * idx];

    if (b == 0) {
        return 1;
    }

    uint16_t w10 = GAME_VAR(uint16_t, Question_State);
    if ((w10 & 0xfe00u) != 0) {
        uint32_t v3c = GAME_VAR(uint32_t, Discard_Left);
        if ((v3c & 0xffu) == 0) {
            return 1;
        }
        int32_t r = (int32_t)CALL(Rand_Range, (uint32_t)b);
        uint32_t hi = (param_1 != 0) ? 0x8000u : 0u;
        CALL(Event_Post, hi | 0x21u, 0u, 0u, 0u);
        CALL(Event_Post, hi | 0x8u, param_1, (((uint32_t)r & 0xffu) << 8) | 0xbu, 0u);
        if (p3z != 0) {
            GAME_VAR(uint16_t, Question_Result) = (uint16_t)r;
            return 1;
        }
        uint32_t addr = Player_Hand + 4u * ((uint32_t)r + 0x351u * idx);
        CALL(Card_Banish, param_1, addr, (param_2 != 0) ? 1u : 0u);
        uint32_t old = GAME_VAR(uint32_t, Discard_Left);
        GAME_VAR(uint32_t, Discard_Left) = old ^ (((old - 1u) ^ old) & 0xffu);
        return 0;
    }

    uint32_t old = GAME_VAR(uint32_t, Discard_Left);
    uint32_t t = ((p3z + param_3) ^ old) & 0xffu;
    uint32_t w = (uint32_t)w10;
    uint32_t nw = ((w & 0xfe00u) + 0x200u) ^ (w & 0x1ffu);
    GAME_VAR(uint32_t, Discard_Left) = old ^ t;
    GAME_VAR(uint16_t, Question_State) = (uint16_t)nw;
    return 0;
}
