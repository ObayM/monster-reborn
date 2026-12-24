#include "../decomp.h"

/* advances a small global state machine through initialization and a scan loop */
GAME_FN(0x595d60, CDECLCALL, uint32_t, StateMachine_Step_595d60, (uint8_t *param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa55c8e);
    switch ((uint8_t)(g & 0xffu)) {
    case 0: {
        uint16_t *p4 = (uint16_t *)(param_1 + 4);
        *p4 = (uint16_t)(*p4 & 0x1fff);
        uint32_t r = CALL_CDECL(0x599e30, (uint32_t)(param_1[2] & 1), 0x47b, 0);
        if (r == 0) {
            return 1;
        }
        break;
    }
    case 1: {
        uint8_t v = (uint8_t)((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3);
        uint8_t shifted = (uint8_t)(v >> (param_1[2] & 1));
        if ((uint8_t)(~shifted) & 1u) {
            CALL_CDECL(0x5bf800, 0x37);
        }
        break;
    }
    case 2: {
        CALL_CDECL(0x40c940, (uint32_t)(param_1[2] & 1), 0x1a, 0x47b, 0);
        uint32_t g2 = GAME_VAR(uint32_t, 0xa55c8e);
        uint8_t a = (uint8_t)(g2 & 0xffu);
        uint16_t low = (uint16_t)(uint8_t)(a + 1u);
        GAME_VAR(uint32_t, 0xa55c8e) = (g2 & 0xffff0000u) | (uint32_t)low;
        return 0;
    }
    case 3: {
        uint8_t a = (uint8_t)(g & 0xffu);
        uint16_t u1 = (uint16_t)((g & 0xff00u) + 0x100u);
        uint16_t u2 = (uint16_t)(u1 ^ (uint16_t)a);
        uint8_t b = (uint8_t)((g >> 8) & 0xffu);

        GAME_VAR(uint32_t, 0xa55c8e) = (g & 0xffff0000u) | (uint32_t)u2;

        uint16_t limit = GAME_VAR(uint16_t, 0xa558b4);
        if ((uint16_t)b < limit) {
            uint32_t pu = CALL_CDECL(0x40cd00, (uint32_t)(u1 >> 8));
            uint32_t *pu32 = (uint32_t *)(uintptr_t)pu;
            uint32_t v = *pu32;

            uint32_t arg1 = v & 0xfffu;
            uint32_t arg2 = ((v >> 12) & 1u) + (((v >> 24) & 0x7fu) * 2u);
            uint32_t u5 = CALL_CDECL(0x4022e0, arg1, arg2, 0);

            uint16_t field1 = *(uint16_t *)(param_1 + 2);
            uint32_t cmd1 = (uint32_t)((((uint32_t)field1 & 1u) << 15) | 0xdfu);
            CALL_CDECL(0x5b9170, cmd1, u5);

            uint16_t field2 = *(uint16_t *)(param_1 + 2);
            uint32_t cmd2 = (uint32_t)((((uint32_t)field2 & 1u) << 15) | 8u);
            uint32_t bit = (uint32_t)(field2 & 1u);
            CALL_CDECL(0x5b9170, cmd2, bit, 0xe, 0);

            uint32_t v2 = *pu32;
            uint32_t idx = ((v2 >> 12) & 1u) + (((v2 >> 24) & 0x7fu) * 2u);
            CALL_CDECL(0x592a50, (uint32_t)(uintptr_t)param_1, idx);
            return 0;
        }

        uint8_t bVar = (uint8_t)((uint8_t)(a + 1u) ^ a);
        uint16_t low = (uint16_t)(u2 ^ (uint16_t)bVar);
        GAME_VAR(uint32_t, 0xa55c8e) = (g & 0xffff0000u) | (uint32_t)low;
        return 0;
    }
    default:
        return 1;
    }

    uint32_t gg = GAME_VAR(uint32_t, 0xa55c8e);
    uint8_t a = (uint8_t)(gg & 0xffu);
    uint8_t bVar = (uint8_t)((uint8_t)(a + 1u) ^ a);
    GAME_VAR(uint32_t, 0xa55c8e) = gg ^ (uint32_t)bVar;
    return 0;
}
