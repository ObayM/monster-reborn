#include "../decomp.h"

/* processes a 16-bit code word from the 0xa550a4/0xa550a2/0xa550a6 globals, updating message buffers and 0xa558ac flags */
GAME_FN(0x40be00, CDECLCALL, uint32_t, sub_40be00, (void)) {
    uint8_t buf[256];
    uint32_t flags = GAME_VAR(uint32_t, 0xa558ac);
    uint32_t code = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    uint32_t di = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t si = (uint32_t)GAME_VAR(uint16_t, 0xa550a6);

    if ((flags & 0x7fu) == 0) {
        flags = flags ^ (((flags + 1u) ^ flags) & 0x7fu);
        GAME_VAR(uint32_t, 0xa558ac) = flags;

        if ((int32_t)code >= 0xa9 && (int32_t)code <= 0xcb) {
            CALL_CDECL(0x5bde30, (uint32_t)(uintptr_t)buf, code);
            CALL_CDECL(0x5bde70, (uint32_t)(uintptr_t)buf, 0x5eb5d8);
            CALL_CDECL(0x5bde70, (uint32_t)(uintptr_t)buf, 0xcc);
            CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)buf);
        } else if (code == 0x8cu) {
            uint32_t v = CALL_CDECL(0x402460, si);
            v = CALL_CDECL(0x402290, v);
            CALL_CDECL(0x5bdf40, (uint32_t)(uintptr_t)buf, 0x8cu, v);
            CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)buf);
        } else {
            CALL_CDECL(0x5bf800, code);
        }

        if (di == 8u) {
            uint32_t v = GAME_VAR(uint32_t, 0xa55d3c);
            uint16_t bit = (uint16_t)((si >> 8) & 1u);
            GAME_VAR(uint16_t, 0xa57814) = (uint16_t)(GAME_VAR(uint16_t, 0xa57814) | bit);
            GAME_VAR(uint32_t, 0xa55d3c) = v ^ ((v ^ si) & 0xffu);
        }

        CALL_CDECL(0x5bf9a0, di, si);
        CALL_CDECL(0x5bf9c0);
        flags = GAME_VAR(uint32_t, 0xa558ac);
    }

    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = *(uint32_t *)(uintptr_t)(obj + 0x1308);
        if (p == 0 || *(uint8_t *)(uintptr_t)(p + 4) == 0) {
            flags &= ~0x4000u;
            GAME_VAR(uint32_t, 0xa558ac) = flags;
        }
        return p;
    }
}
