#include "../decomp.h"

/* validates some encoded field against globals, updates a flag and clears a bit in a status word */
GAME_FN(0x40bad0, CDECLCALL, void, sub_40bad0, (void)) {
    uint32_t self = GAME_VAR(uint32_t, 0x5f2fdc);
    uint32_t bit = (GAME_VAR(uint32_t, 0xa550a0) & 0xffff) >> 15;
    uint32_t low = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
    uint32_t hi0 = GAME_VAR(uint16_t, 0xa550a2);
    uint32_t hi1 = GAME_VAR(uint16_t, 0xa550a6);

    if (self != 0) {
        uint16_t local;
        uint32_t p = CALL_THIS(0x418b50, self, &local);
        uint16_t val = *(uint16_t *)p;
        uint32_t v = val;

        if ((v & 1) != bit) return;
        if (((v >> 1) & 0x1f) != low) return;
        if (((v >> 6) & 0xff) != hi1) return;

        GAME_VAR(uint8_t, 0x5f2fe0) = 1;
        if (hi0 != 0) {
            uint32_t r = (hi0 == 1) ? CALL_CDECL(0x5bf180) : CALL_CDECL(0x5bf1a0);
            if (r == 0) return;
        }
        GAME_VAR(uint32_t, 0xa558ac) &= 0xffffbfff;
        return;
    }

    if ((int32_t)low < 0x10) return;

    if (hi0 != 0) {
        uint32_t r = (hi0 == 1) ? CALL_CDECL(0x5bf180) : CALL_CDECL(0x5bf1a0);
        if (r == 0) return;
    }
    GAME_VAR(uint32_t, 0xa558ac) &= 0xffffbfff;
}
