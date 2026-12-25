#include "../decomp.h"

GAME_FN(0x5a9870, CDECLCALL, uint32_t, sub_5a9870, (uint32_t param_1, uint32_t param_2)) {
    if ((GAME_VAR(uint32_t, 0xa57810) & 0xfe00u) != 0) {
        GAME_VAR(uint16_t, 0xa57822) = GAME_VAR(uint16_t, 0xa558b4);
        return 1;
    }

    if (((((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u) >> (param_1 & 31u) & 1u) == 0) {
        CALL(sub_5bf800, 0xf1u);
        CALL(SetGlobalPair_5bf9a0, 4u, 0u);
    } else {
        int32_t id = (int32_t)(CALL(Card_GetId, param_2) & 0xffffu);
        uint16_t result = 0;

        if (id == 0x479) {
            if (CALL(Player_CheckCardConditions, param_1, 0x548u) != 0) {
                result = 10;
            }
            if (CALL(Player_CheckCardConditions, param_1, 0x4e5u) != 0) {
                result = 15;
            }
            GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)(result - 1);
        } else if (id == 0x47a) {
            int32_t idx = (int32_t)CALL(Slot_PickBest, param_1, 1u - param_1,
                                               0xffffffffu, 1u, 0u);
            if (idx >= 0) {
                uint32_t parity = (0xffffffffu - param_1) & 1u;
                uint32_t off = (uint32_t)idx * 0x90u + parity * 0xd44u;
                uint32_t value = FIELD(uint16_t, (void *)0xa55d74, off) & 0xfffu;
                result = (uint16_t)CALL(Bits_Get20, value);
            }
            GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)(result - 1);
        }
    }

    {
        uint32_t old = GAME_VAR(uint32_t, 0xa57810);
        uint32_t newValue = ((old & 0xfe00u) + 0x200u) ^ (old & 0x1ffu);
        GAME_VAR(uint16_t, 0xa57810) = (uint16_t)newValue;
    }

    return 0;
}
