#include "../decomp.h"

/* Maps a screen point (x,y) to a 16-bit slot code (low byte = side flag, high byte = slot), or -1 if out of range */
static uint32_t Helper_EDX_45c3b0(uint32_t a, uint32_t b) {
    /* callee returns a value pair in EAX:EDX and only EDX is used, which the CALL_ macros cannot return */
    uint64_t r = ((uint64_t (__attribute__((cdecl)) *)(uint32_t, uint32_t))0x45c3b0)(a, b);
    return (uint32_t)(r >> 32);
}

GAME_FN(0x45c3f0, CDECLCALL, uint32_t, sub_45c3f0, (int32_t x, int32_t y)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa54e5c);
    uint32_t side;
    int32_t w, esi, ecx, h, idx, q;
    uint32_t edx1, edx2, edx3;

    if (y < 300) {
        side = (~g) & 1;
        y = 600 - y;
    } else {
        side = g & 1;
    }
    w = (int32_t)GAME_VAR(uint32_t, 0x5db568) - (int32_t)GAME_VAR(uint32_t, 0x5db560);
    edx1 = Helper_EDX_45c3b0(g & 1, 5);
    edx2 = Helper_EDX_45c3b0(GAME_VAR(uint32_t, 0xa54e5c) & 1, 0);
    h = (int32_t)(edx1 - edx2);
    esi = w / 2 - (int32_t)GAME_VAR(uint32_t, 0x5db560) + x;
    edx3 = Helper_EDX_45c3b0(GAME_VAR(uint32_t, 0xa54e5c) & 1, 0);
    ecx = h / 2 - (int32_t)edx3 + y;

    if (esi <= -w || esi >= w * 6 || ecx >= h * 2) {
        return 0xffffffffu;
    }
    idx = (esi + w) / w - 1;
    if (side == ((~GAME_VAR(uint32_t, 0xa54e5c)) & 1)) {
        idx = 4 - idx;
    }
    if (idx == -1) {
        if (ecx < 0) {
            return (((1u - side) & 0xff)) | 0xf00u;
        }
        q = ecx / h;
        return ((q >= 1 ? 0x0cu : 0x0au) << 8) | (side & 0xff);
    }
    if (idx == 5) {
        if (ecx < 0) {
            return (side & 0xff) | 0xf00u;
        }
        q = ecx / h;
        return ((uint32_t)((q < 1) + 0xd) & 0xff) << 8 | (side & 0xff);
    }
    q = ecx / h;
    return ((((uint32_t)q * 5u + (uint32_t)idx) & 0xff) << 8) | (side & 0xff);
}
