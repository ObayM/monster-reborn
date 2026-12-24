#include "../decomp.h"

/* periodic state-machine update: converts a card id and advances a 7-bit state counter */
GAME_FN(0x40ae80, CDECLCALL, uint32_t, sub_40ae80, (void)) {
    uint32_t arg = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t idx = (GAME_VAR(uint32_t, 0xa550a0) & 0xffffu) >> 15;
    CALL_CDECL(0x402460, arg);

    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;
    uint32_t kind = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;

    if (state == 0) {
        uint32_t rec = CALL_CDECL(0x41cf60, idx, kind);
        if (rec != 0) {
            CALL_CDECL(0x44ef40, 6);
            CALL_THIS(0x43c750, rec);
        }
        uint32_t old = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t delta = ((old + 1u) ^ old) & 0x7fu;
        uint32_t nv = old ^ delta;
        GAME_VAR(uint32_t, 0xa558ac) = nv;
        return nv;
    }

    if (state != 1) {
        return state - 1u;
    }

    {
        uint32_t r = CALL_THIS(0x41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((uint8_t)r != 0) {
            return r;
        }
        uint32_t v = GAME_VAR(uint32_t, 0xa558ac) & ~0x4000u;
        GAME_VAR(uint32_t, 0xa558ac) = v;
        return v;
    }
}
