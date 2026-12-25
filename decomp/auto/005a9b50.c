#include "../decomp.h"

static void AdvanceState_5a9b50(void) {
    uint32_t s = GAME_VAR(uint16_t, 0xa57810);
    uint32_t v = (((s & 0xfe00u) + 0x200u) ^ (s & 0x1ffu)) & 0xffffu;
    GAME_VAR(uint16_t, 0xa57810) = (uint16_t)v;
}

static void AdvanceStateSpecial_5a9b50(void) {
    uint32_t s = GAME_VAR(uint16_t, 0xa57810);
    uint32_t v = ((~s) & 0x1ffu) ^ ((s & 0xfe00u) - 1u);
    GAME_VAR(uint16_t, 0xa57810) = (uint16_t)v;
}

/* state-machine dispatcher for a per-side sequence */
GAME_FN(0x5a9b50, CDECLCALL, uint32_t, sub_5a9b50, (uint32_t param_1)) {
    uint32_t state = GAME_VAR(uint16_t, 0xa57810);

    switch (state >> 9) {
    case 0: {
        uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (((b >> 1) & 3u) >> (param_1 & 31u)) & 1u;
        if (bit == 0u) {
            CALL(sub_5bf800, 0xf4u);
        }
        AdvanceState_5a9b50();
        return 0;
    }
    case 1: {
        CALL(Player_SetFlagBit_579930, 1u - param_1, 3u, 1u);
        CALL(Player_SetFlagBit_579930, 1u - param_1, 4u, 1u);
        CALL(sub_5929d0);

        uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (((b >> 1) & 3u) >> (param_1 & 31u)) & 1u;
        if (bit != 0u) {
            uint32_t r = CALL(sub_5b04f0, param_1);
            GAME_VAR(uint16_t, 0xa57822) = (uint16_t)r;
            AdvanceState_5a9b50();
            return 0;
        }

        uint32_t r = CALL(sub_5aa440, 0x10000u);
        if (r == 0u) {
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0u) {
                AdvanceStateSpecial_5a9b50();
            }
            return 0;
        }

        r = CALL(sub_5aa480);
        if (r != 0u) {
            CALL(Event_Dispatch, 1u);
            GAME_VAR(uint16_t, 0xa57822) = GAME_VAR(uint16_t, 0xa5504c);
            AdvanceState_5a9b50();
            return 0;
        }
        return 0;
    }
    case 2: {
        uint32_t a1 = (param_1 != 0u) ? 0x8008u : 0x0008u;
        uint32_t a2 = 1u - param_1;
        uint32_t a3 = ((uint32_t)GAME_VAR(uint8_t, 0xa57822) << 8) | 0x0bu;
        CALL(Event_Post_5b9170, a1, a2, a3, 0u);
        AdvanceState_5a9b50();
        return 0;
    }
    case 3: {
        uint32_t r = CALL(sub_56d3f0, param_1);
        CALL(Player_SetFlagBit_579930, 1u - param_1, 3u, r);
        return 1;
    }
    default:
        return 1;
    }
}
