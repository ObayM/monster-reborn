#include "../decomp.h"

/* advances the low byte of the state byte and increments the high byte */
static uint16_t advance_state_5a5a40(uint16_t s) {
    return (uint16_t)(((uint32_t)(s & 0xff00u) + 0x100u) ^ (uint32_t)(s & 0xffu));
}

GAME_FN(0x5a5a40, THISCALL, uint32_t, StateMachine_5a5a40, (void *self)) {
    uint16_t s;
    uint32_t bit;
    switch (GAME_VAR(uint16_t, 0xa577fe) >> 8) {
    case 0: {
        uint32_t entry;
        uint16_t sel;
        bit = (uint32_t)GAME_VAR(uint16_t, 0xa577fa) & 1u;
        entry = bit ? GAME_VAR(uint32_t, 0xa57174) : GAME_VAR(uint32_t, 0xa56430);
        if (entry & 0x800000u) return 1;
        sel = GAME_VAR(uint16_t, 0xa577fa);
        CALL_CDECL(0x5b9170, ((uint32_t)(sel & 1u) << 15) | 0x52u, 0u, 0u, 0u);
        s = GAME_VAR(uint16_t, 0xa577fe);
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffc;
        GAME_VAR(uint16_t, 0xa577fe) = advance_state_5a5a40(s);
        return 0;
    }
    case 0x0a: {
        bit = (uint32_t)GAME_VAR(uint16_t, 0xa577fa) & 1u;
        if (CALL_CDECL(0x5a0dd0, bit) != 0) {
            CALL_CDECL(0x5bf800, 0xe5u);
            CALL_CDECL(0x5bf9a0, 3u, 2u);
            s = GAME_VAR(uint16_t, 0xa577fe);
            GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x1400u);
            return 0;
        }
        CALL_CDECL(0x5bf800, 0xe6u);
        CALL_CDECL(0x5bf9a0, 1u, 0u);
        s = GAME_VAR(uint16_t, 0xa577fe);
        GAME_VAR(uint16_t, 0xa577fe) = advance_state_5a5a40(s);
        return 0;
    }
    case 0x0b: {
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) return 1;
        s = GAME_VAR(uint16_t, 0xa577fe);
        GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    case 0x14: {
        uint16_t mode = GAME_VAR(uint16_t, 0xa558b4);
        if (mode == 0) {
            GAME_VAR(uint16_t, 0xa57800) &= 0x7fff;
            GAME_VAR(uint16_t, 0xa577fa) &= 0xff;
            s = GAME_VAR(uint16_t, 0xa577fe);
            GAME_VAR(uint16_t, 0xa577fe) = advance_state_5a5a40(s);
            return 0;
        }
        if (mode == 1) return 1;
        s = GAME_VAR(uint16_t, 0xa577fe);
        GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    case 0x15: {
        uint16_t sel;
        uint32_t ecx_hi;
        bit = (uint32_t)GAME_VAR(uint16_t, 0xa577fa) & 1u;
        if (CALL_CDECL(0x5a4090, bit) == 0) return 0;
        if (GAME_VAR(uint16_t, 0xa57800) & 0x8000u) return 1;
        sel = GAME_VAR(uint16_t, 0xa577fa);
        ecx_hi = (uint32_t)self & 0xffff0000u;
        CALL_CDECL(0x5b9170, ecx_hi | ((uint32_t)(sel & 1u) << 15) | 0x54u, 0u, 0u, 0u);
        s = GAME_VAR(uint16_t, 0xa577fe);
        GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    default: {
        uint32_t r;
        if (CALL_CDECL(0x5a0cd0) != 0) return 0;
        if (GAME_VAR(uint32_t, 0xa54e54) & 0x102u) {
            s = GAME_VAR(uint16_t, 0xa577fe);
            GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x0a00u);
        }
        r = CALL_CDECL(0x481a10);
        if (r == 3) {
            CALL_CDECL(0x44ef40, 1u);
            s = GAME_VAR(uint16_t, 0xa577fe);
            GAME_VAR(uint16_t, 0xa57800) &= 0x7fff;
            GAME_VAR(uint16_t, 0xa577fa) &= 0xff;
            GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)((s & 0xffu) | 0x1500u);
            return 0;
        }
        if (r == 5) {
            CALL_CDECL(0x44ef40, 1u);
            return 1;
        }
        return 0;
    }
    }
}
