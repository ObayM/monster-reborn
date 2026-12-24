#include "../decomp.h"

static void sub_5995e0_apply(uint32_t v)
{
    uint16_t w = GAME_VAR(uint16_t, 0xa55c8a);
    uint32_t d = GAME_VAR(uint32_t, 0xa55c8c);
    int32_t hi = (int32_t)((w >> 8) & 0xffu);
    int32_t diff = hi - (int32_t)v;
    uint32_t c = (diff < 0) ? 0u : (uint32_t)diff;
    uint16_t neww = (uint16_t)(((c & 0xffu) << 8) | (uint32_t)(w & 0xffu));
    uint32_t dlow = d & 0xffu;
    uint32_t m;
    uint32_t x;

    GAME_VAR(uint16_t, 0xa55c8a) = neww;
    m = ((int32_t)v < (int32_t)dlow) ? v : dlow;
    x = (m ^ (d & 0xffu)) & 0xffu;
    GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8c) ^ (uint16_t)x);
}

GAME_FN(0x5995e0, THISCALL, uint32_t, sub_5995e0, (uint32_t self))
{
    uint32_t idx;
    uint32_t base;
    uint16_t w0;
    uint32_t bit;
    int32_t r;
    uint32_t mode;
    uint32_t key;
    uint32_t casev;

    idx = GAME_VAR(uint32_t, 0xa55c80) & 0xffffu;
    base = 0xa55b2c + idx * 0x14u;
    w0 = *(uint16_t *)base;
    CALL_CDECL(0x598ed0, (self & 0xffff0000u) | (uint32_t)w0);

    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x4000u) != 0) return 0;
    if (GAME_VAR(uint16_t, 0xa558a8) != 0) return 0;

    bit = (uint32_t)(*(uint8_t *)(base + 2)) & 1u;
    r = (int32_t)CALL_CDECL(0x56a030, bit);
    mode = 0xf0u;
    if (r >= 0) mode = 0xf1u;
    key = (mode << 16) | (mode & 0xffffu);
    if (CALL_CDECL(0x5aa440, key) == 0) goto done;

    casev = GAME_VAR(uint32_t, 0xa55048);
    if (casev == 0) {
        uint32_t a44 = GAME_VAR(uint32_t, 0xa55044);
        uint32_t idxc = GAME_VAR(uint32_t, 0xa5504c);
        uint32_t wordaddr = 0xa55d74 + 0x90u * idxc + 4u * (0x351u * (a44 & 1u));
        uint32_t edi = (uint32_t)(*(uint16_t *)wordaddr) & 0xfffu;
        if (CALL_CDECL(0x599140, base, a44, 0, idxc) == 0) goto done;
        if (CALL_CDECL(0x5aa480) == 0) goto done;
        sub_5995e0_apply(CALL_CDECL(0x4026c0, edi) & 0xffffu);
        CALL_CDECL(0x577b30, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c));
    } else if (casev == 0xb) {
        uint32_t b = (uint32_t)(*(uint8_t *)(base + 2)) & 1u;
        uint32_t a44 = GAME_VAR(uint32_t, 0xa55044);
        uint32_t idxc, wordaddr, edi, res;
        if (b != a44) return 0;
        idxc = GAME_VAR(uint32_t, 0xa5504c);
        wordaddr = 0xa56434 + 4u * (idxc + 0x351u * b);
        edi = (uint32_t)(*(uint16_t *)wordaddr) & 0xfffu;
        if (CALL_CDECL(0x599140, base, b, 0xb, idxc) == 0) goto done;
        if (CALL_CDECL(0x5aa480) == 0) goto done;
        sub_5995e0_apply(CALL_CDECL(0x4026c0, edi) & 0xffffu);
        res = CALL_CDECL(0x5700f0, *(uint8_t *)(base + 2) & 1u, 0xb, GAME_VAR(uint32_t, 0xa5504c), 0);
        CALL_CDECL(0x575af0, *(uint8_t *)(base + 2) & 1u, res, 0);
    }
done:
    return ((uint32_t)(*(uint16_t *)0xa55c8a) & 0xff00u) == 0;
}
