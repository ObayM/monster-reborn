#include "../decomp.h"

static uint16_t AdvanceState_5ac870(uint16_t old)
{
    uint32_t t = ((uint32_t)old & 0xffe0u) + 0x20u;
    uint32_t d = (t ^ (uint32_t)old) & 0xfe0u;
    return (uint16_t)((uint32_t)old ^ d);
}

/* steps a packed state field and handles states 0 and 1 */
GAME_FN(0x5ac870, THISCALL, uint32_t, sub_5ac870, (uint32_t self))
{
    uint16_t state_word = GAME_VAR(uint16_t, 0x0a5508e);
    uint32_t state = ((uint32_t)state_word >> 5) & 0x7fu;

    if (state == 0) {
        uint32_t v80 = GAME_VAR(uint32_t, 0x0a55080);
        uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, 0x0a54e5c) >> 1) & 3u;
        sel >>= (v80 & 1u);

        if (sel & 1u) {
            uint32_t arg1 = v80 & 1u;
            uint32_t arg3 = (v80 >> 14) & 1u;
            uint32_t arg2 = GAME_VAR(uint32_t, 0x0a55084) & 0xffffu;
            uint32_t r = CALL_CDECL(0x5ae270, arg1, arg2, arg3, 0u);
            GAME_VAR(uint16_t, 0x0a558b4) = (uint16_t)r;
        } else {
            CALL_CDECL(0x5bf800, 0xf7u);
            uint32_t arg = (uint32_t)GAME_VAR(uint16_t, 0x0a55084);
            uint32_t id = CALL_CDECL(0x4022e0, arg) & 0xffffu;
            uint32_t now80 = GAME_VAR(uint32_t, 0x0a55080);
            uint32_t high = ((~now80) >> 14) & 1u;
            uint32_t pair_val = id | (high << 16);
            CALL_CDECL(0x5bf9a0, 6u, pair_val);
        }

        GAME_VAR(uint16_t, 0x0a5508e) =
            AdvanceState_5ac870(GAME_VAR(uint16_t, 0x0a5508e));
        return 0;
    }

    if (state == 1) {
        uint32_t src = (uint32_t)GAME_VAR(uint8_t, 0x0a558b4) & 1u;
        uint32_t old80 = GAME_VAR(uint32_t, 0x0a55080);
        uint32_t ecx_val = old80 & 0xffff7fffu;
        uint32_t new80 = ecx_val | (src << 15);

        GAME_VAR(uint32_t, 0x0a55080) = new80;
        if ((new80 & 0x8000u) == 0) {
            new80 |= 0x4000u;
            GAME_VAR(uint32_t, 0x0a55080) = new80;
        }

        return CALL_THIS(0x5abd00, ecx_val);
    }

    return CALL_THIS(0x5abd00, self);
}
