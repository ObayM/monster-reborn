#include "../decomp.h"

static void State_Adjust(int32_t delta) {
    uint32_t v = GAME_VAR(uint32_t, 0xa55c8e);
    uint8_t lo = (uint8_t)v;
    uint8_t diff = (uint8_t)((uint8_t)(lo + delta) ^ lo);
    GAME_VAR(uint32_t, 0xa55c8e) = v ^ (uint32_t)diff;
}

/* state-machine step for one game object, returning 1 when handled by the fast path */
GAME_FN(0x5948b0, CDECLCALL, uint32_t, sub_5948b0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t probe = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    probe = (probe >> (FIELD(uint8_t, param_1, 2) & 1)) & 1;
    if (probe != 0) {
        CALL_CDECL(0x5b3fa0, param_1, param_2, 0x12c);
        CALL_CDECL(0x592a50, param_1, 1);
        return 1;
    }

    uint32_t state = GAME_VAR(uint32_t, 0xa55c8e) & 0xff;
    switch (state) {
    case 0: {
        CALL_CDECL(0x5bf800, 0x65);
        uint16_t v = FIELD(uint16_t, param_1, 4);
        FIELD(uint16_t, param_1, 4) = (uint16_t)(v & 0x1fff);
        break;
    }
    case 1: {
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) {
            State_Adjust(-1);
            return 0;
        }
        CALL_CDECL(0x5929d0);
        uint32_t a = CALL_CDECL(0x5aa440, 0xe000e0);
        uint32_t u = GAME_VAR(uint32_t, 0xa55044);
        if (a == 0) {
            return 0;
        }
        uint32_t sum = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        uint32_t word = ((uint32_t)(uint8_t)sum << 8) | (uint8_t)u;
        if (CALL_CDECL(0x57a470, param_1, word) == 0) {
            return 0;
        }
        if (CALL_CDECL(0x592b00, param_1, u, sum) == 0) {
            return 0;
        }
        State_Adjust(1);
        return 0;
    }
    case 2: {
        CALL_CDECL(0x5bf800, 0x7f);
        CALL_CDECL(0x5bf9a0, 2, 0);
        break;
    }
    case 3: {
        CALL_CDECL(0x592a50, param_1, GAME_VAR(uint32_t, 0xa558b4) + 1);
        return 1;
    }
    default:
        return 0;
    }

    State_Adjust(1);
    return 0;
}
