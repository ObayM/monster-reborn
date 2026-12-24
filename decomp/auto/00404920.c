#include "../decomp.h"

/* advances the 7-bit state counter; when it wraps, updates the state word and notifies the object at 0x5f33f0 */
GAME_FN(0x404920, CDECLCALL, void, sub_404920, (uint32_t param)) {
    uint32_t v = (GAME_VAR(uint32_t, 0xa550a0) & 0xffff) >> 15;
    uint32_t a = GAME_VAR(uint32_t, 0xa558ac);
    if ((a & 0x7f) == 0) {
        volatile uint32_t pad; /* keeps the frame 4 bytes deeper, matching the original's conditional push ebx */
        pad = 0;
        a ^= ((a + 1) ^ a) & 0x7f;
        GAME_VAR(uint32_t, 0xa558ac) = a;
        if (param == 3) {
            CALL_CDECL(0x413a90, v);
        } else if ((GAME_VAR(uint8_t, 0xa577fa) & 0xe) == 6) {
            CALL_CDECL(0x413ac0);
        }
        {
            uint16_t w = (uint16_t)(((param & 7) << 1) | (GAME_VAR(uint16_t, 0xa577fa) & 0xfff1));
            GAME_VAR(uint16_t, 0xa577fa) = w;
        }
        CALL_THIS(0x481230, GAME_VAR(uint32_t, 0x5f33f0), v, param);
        return;
    }
    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33f0);
        uint32_t *vtbl = (uint32_t *)GAME_VAR(uint32_t, obj);
        uint32_t r = CALL_THIS(vtbl[1], obj);
        if ((r & 0xff) == 0) {
            GAME_VAR(uint32_t, 0xa558ac) = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfff;
        }
    }
}
