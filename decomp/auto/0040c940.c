#include "../decomp.h"

/* resets board state buffers and dispatches setup for the selected card/state index */
GAME_FN(0x40c940, CDECLCALL, void, sub_40c940, (uint32_t param_1, int32_t param_2, uint32_t param_3, uint32_t param_4)) {
    GAME_VAR(uint16_t, 0x00a582a0) = (uint16_t)(((uint32_t)param_2 << 1) | (param_1 & 1u));
    GAME_VAR(uint16_t, 0x00a582a2) = 0;

    CALL_CDECL(0x005bddf0, 0x00a582a4u, 0x200u);
    CALL_CDECL(0x005bddf0, 0x00a584a4u, 0x100u);

    uint32_t bit = ((((uint32_t)GAME_VAR(uint8_t, 0x00a54e5c) >> 1) & 3u) >> (param_1 & 31u)) & 1u;
    if (param_2 < 6 || bit == 0) {
        CALL_CDECL(0x00599e30, param_1, param_3, param_4);

        uint32_t alloc = CALL_CDECL(0x0054a1d0, 0x2b4u);
        uint32_t item = 0;
        if (alloc != 0) {
            item = CALL_THIS(0x0043a060, alloc, param_1, (uint32_t)param_2);
        }

        uint32_t base = GAME_VAR(uint32_t, 0x005f3280);
        uint32_t objaddr = base + 0x1304u;
        uint32_t *objp = (uint32_t *)objaddr;
        uint32_t vtbl = objp[0];
        CALL_THIS(((uint32_t *)vtbl)[1], objp);

        if (item != 0) {
            objp[1] = item;
            objp[3] = objaddr;
            objp[2] = objaddr;
        }
        return;
    }

    if (param_2 == 6) {
        uint32_t r = CALL_CDECL(0x00402460, param_3, param_4);
        CALL_CDECL(0x005af5a0, param_1, r);
        return;
    }

    uint32_t shifted;
    if (param_2 <= 0x16) {
        shifted = (uint32_t)(param_2 - 6);
    } else {
        if (param_2 < 0x18) return;
        if (param_2 > 0x27) return;
        shifted = (uint32_t)(param_2 - 0x17);
    }

    uint32_t r = CALL_CDECL(0x00402460, param_3, param_4, shifted);
    CALL_CDECL(0x005afe10, param_1, r);
}
