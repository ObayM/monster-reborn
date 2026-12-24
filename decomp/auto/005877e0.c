#include "../decomp.h"

/* advances a global 16-bit mode value based on card and player-state checks */
GAME_FN(0x5877e0, CDECLCALL, uint16_t, sub_5877e0, (uint32_t p)) {
    uint32_t esi, eax, id, hi, low, tmp, ptr, r;
    uint16_t w;
    uint8_t state, a, c;

    w = *(uint16_t *)(p + 2);
    esi = (((uint32_t)w >> 14) & 1u) ^ ((uint32_t)w & 1u);

    if ((*(uint8_t *)(p + 4) & 4u) != 0) {
        return 0;
    }

    state = GAME_VAR(uint8_t, 0xa55c8a);
    if (state == 0x7e) {
        eax = CALL_CDECL(0x579890);
        return eax & 0xffff0000u;
    }

    if (state != 0x7f) {
        if (state != 0x80) {
            return 0;
        }

        eax = CALL_CDECL(0x56a000, esi);
        if ((int32_t)eax < 3) {
            return eax & 0xffff0000u;
        }

        eax = CALL_CDECL(0x570b40, esi);
        if (eax == 0) {
            return 0;
        }

        eax = CALL_CDECL(0x56cbd0, esi, 0x2e1);
        if (eax == 0) {
            return 0;
        }

        eax = CALL_CDECL(0x56cbd0, esi, 0x2f4);
        if (eax == 0) {
            return 0;
        }

        eax = CALL_CDECL(0x56cbd0, esi, 0x320);
        if (eax == 0) {
            return 0;
        }

        GAME_VAR(uint16_t, 0xa55c8a) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa55c8a) & 0x00ffu);
        a = GAME_VAR(uint8_t, 0xa55c8a);
        c = (uint8_t)(((uint8_t)(a - 1u)) ^ a);
        GAME_VAR(uint16_t, 0xa55c8a) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa55c8a) ^ (uint16_t)c);
        CALL_CDECL(0x579810);
    }

    w = GAME_VAR(uint16_t, 0xa55c8a);
    hi = ((uint32_t)w >> 8) & 0xffu;

    if (hi == 0) {
        id = 0x2e1;
    } else if (hi == 1) {
        id = 0x2f4;
    } else if (hi == 2) {
        id = 0x320;
    } else {
        id = *(uint32_t *)((uint8_t *)guest_frame() + 8);
    }

    eax = CALL_CDECL(0x402460, id);
    ptr = (uint32_t)((uint8_t *)guest_frame() + 8);
    r = CALL_CDECL(0x56cac0, esi, eax, ptr);
    if (r != 0) {
        CALL_CDECL(0x5adb10, esi, ptr, 1, 0x20, 0xe, esi);
    }

    w = GAME_VAR(uint16_t, 0xa55c8a);
    low = (uint32_t)w & 0xffu;
    tmp = (((uint32_t)w & 0xff00u) + 0x100u) ^ low;
    GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)tmp;

    eax = tmp & 0xff00u;
    return ((eax < 0x300u) ? 1u : 0u) + 0x7eu;
}
