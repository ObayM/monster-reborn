#include "../decomp.h"

/* state-machine tick updating the game's scenario/event counters */
GAME_FN(0x4072b0, CDECLCALL, void, sub_4072b0, (void)) {
    uint32_t ab = GAME_VAR(uint32_t, 0xa550a0);
    uint32_t side = (ab & 0xffffu) >> 15;
    uint32_t id = CALL_CDECL(0x402460, (ab >> 16) & 0xffffu) & 0xffffu;

    uint32_t a4 = GAME_VAR(uint32_t, 0xa550a4);
    uint32_t local_4 = a4 & 0xffu;
    uint32_t v5 = (a4 >> 8) & 0xffu;
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;

    if (state == 0) {
        uint32_t rec = CALL_CDECL(0x41cf60, side, 0xe);
        if (*(uint32_t *)(rec + 0x10u) != id) {
            CALL_CDECL(0x56c910, side, id);
            CALL_CDECL(0x44ef40, 7);
            rec = CALL_CDECL(0x41cf60, side, 0xe);
            CALL_THIS(0x43c730, rec, id);
        }
        uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t d = ((v + 1u) ^ v) & 0x7fu;
        GAME_VAR(uint32_t, 0xa558ac) = v ^ d;
        return;
    }

    if (state == 1) {
        uint32_t r = CALL_THIS(0x41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((r & 0xffu) == 0) {
            uint32_t a = side & 1u;
            uint32_t bval = *(uint8_t *)(0xa55d6au + a * 0xd44u);

            CALL_CDECL(0x56c7c0, side, bval - 1u, 0xa558b0u);

            uint32_t rem = (uint32_t)((int32_t)v5 % 5);
            uint32_t a5 = GAME_VAR(uint32_t, 0xa558b0) & 0xfffu;

            uint16_t local_6 = (uint16_t)((side & 1u) | 0x805cu);
            uint16_t local_8 = (uint16_t)(((rem & 0xffu) << 6) | (local_4 & 1u) | 0x800au);

            CALL_CDECL(0x40cdb0, a5, (uint32_t)&local_6, (uint32_t)&local_8);

            uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
            uint32_t d = ((v + 1u) ^ v) & 0x7fu;
            GAME_VAR(uint32_t, 0xa558ac) = v ^ d;
        }
        return;
    }

    if (state == 2) {
        CALL_CDECL(0x5686e0, local_4, v5, 0xa558b0u, 1);
        GAME_VAR(uint32_t, 0xa558ac) &= 0xffffbfffu;
    }
}
