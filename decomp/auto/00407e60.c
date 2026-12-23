#include "../decomp.h"

/* advances the per-player slot state machine based on the current input flags */
GAME_FN(0x407e60, CDECLCALL, uint32_t, Slot_UpdateState_407e60, (void)) {
    uint32_t a0 = GAME_VAR(uint32_t, 0xa550a0);
    uint32_t uVar7 = (a0 & 0xffffu) >> 15;
    uint32_t uVar2 = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t w6 = (uint32_t)GAME_VAR(uint16_t, 0xa550a6);
    uint32_t bit0 = w6 & 1u;
    uint32_t flagbit = w6 & 2u;
    uint32_t a7 = (uint32_t)GAME_VAR(uint8_t, 0xa550a7);
    uint32_t a4_low = GAME_VAR(uint32_t, 0xa550a4) & 0xffu;
    uint8_t *slot = (uint8_t *)(0x00a55d74u + uVar2 * 0x90u + uVar7 * 0xd44u);

    if ((FIELD(uint32_t, slot, 0) & 0xfffu) == 0) {
        uint32_t f = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
        GAME_VAR(uint32_t, 0xa558ac) = f;
        return f;
    }

    uint32_t mode = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;

    if (mode == 0) {
        if (bit0 != 0) {
            CALL_CDECL(0x403dd0, uVar7);
        }
        uint32_t f = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t nf = f ^ (((f + 1u) ^ f) & 0x7fu);
        GAME_VAR(uint32_t, 0xa558ac) = nf;
        return nf;
    }

    if (mode == 1) {
        uint8_t b6 = FIELD(uint8_t, slot, 6);
        uint32_t high;
        if (a7 != 0) {
            high = a4_low;
        } else {
            high = 1u - (((uint32_t)b6 >> 1) & 1u);
        }
        uint32_t payload = uVar7
                         | ((uVar2 & 0xffu) << 8)
                         | (((uint32_t)b6 & 1u) << 16)
                         | (high << 24);
        CALL_CDECL(0x40cd70, 2u, payload);
        if (flagbit != 0) {
            CALL_CDECL(0x570710, uVar7, uVar2, 1u, 1u);
        }
        uint32_t f = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t nf = f ^ (((f + 1u) ^ f) & 0x7fu);
        GAME_VAR(uint32_t, 0xa558ac) = nf;
        return nf;
    }

    if (mode == 2) {
        if (a7 != 0) {
            uint32_t f = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
            GAME_VAR(uint32_t, 0xa558ac) = f;
            return f;
        }

        uint16_t w = FIELD(uint16_t, slot, 6);
        uint16_t nw = (uint16_t)(w ^ 2u);
        FIELD(uint16_t, slot, 6) = nw;

        if ((nw & 2u) != 0) {
            uint16_t seq = GAME_VAR(uint16_t, 0xa55d60);
            FIELD(uint16_t, slot, 4) = seq;
            GAME_VAR(uint16_t, 0xa55d60) = (uint16_t)(seq + 1u);
        } else {
            CALL_CDECL(0x56af90, uVar7, uVar2);
        }

        uint32_t f = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
        GAME_VAR(uint32_t, 0xa558ac) = f;
        return f;
    }

    return mode - 2u;
}
