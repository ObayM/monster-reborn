#include "../decomp.h"

/* updates per-side field state and stamps a side's rolling byte into a card's high byte, clearing a global pending bit */
GAME_FN(0x40bbb0, CDECLCALL, uint32_t, sub_40bbb0_40bbb0, (void)) {
    uint32_t d0 = GAME_VAR(uint32_t, 0xa550a0);
    uint32_t d4 = GAME_VAR(uint32_t, 0xa550a4);
    uint32_t side = (d0 & 0xffffu) >> 15;
    uint32_t esi = (d0 >> 16) & 0xffffu;
    uint32_t ebp = d4 & 0xffffu;
    uint32_t w = (d4 >> 16) & 0xffffu;

    uint32_t r0 = CALL_CDECL(0x402460, ebp);
    uint32_t slotA = ((r0 & 0xfffu) | ((side & 1u) << 12)) | 0x4000u;

    uint32_t ptr = 0;
    int do_tail = 0;

    if ((int32_t)esi < 5) {
        uint32_t slotC = (uint32_t)((int32_t)w % 10);
        int32_t q = (int32_t)w / 10;
        uint32_t slot4 = (q == 0) ? 1u : 0u;
        uint32_t slotD, slotB;
        if ((int32_t)esi < 10) {
            slotD = (uint32_t)((int32_t)esi % 5);
            slotB = (uint32_t)(((int32_t)esi / 5) * 5);
        } else {
            slotD = 0;
            slotB = esi;
        }
        uint32_t t = ((slotC & 0xffu) & 1u) | ((slot4 & 1u) << 1);
        uint32_t thisPtr = GAME_VAR(uint32_t, 0x5f300c);
        uint32_t built = (t << 8) | (slotD & 0xffu);
        built = ((built << 5) | (slotB & 0x1fu));
        built = (built << 1) | (side & 1u);
        slotB = (slotB & 0xffff0000u) | (built & 0xffffu);

        uint32_t r2 = CALL_CDECL(0x402460, ebp) & 0xffffu;
        CALL_THIS(0x41d160, thisPtr, r2, (uint32_t)&slotB);
        CALL_CDECL(0x568610, side, (uint32_t)((int32_t)esi % 5),
                   (uint32_t)&slotA, slotC, slot4);
        ptr = CALL_CDECL(0x5700f0, side, esi, 0);
        do_tail = 1;
    } else if (!((int32_t)esi > 10)) {
        uint32_t flag = (w == 0) ? 1u : 0u;
        uint32_t c1, e1;
        if ((int32_t)esi < 10) {
            c1 = (uint32_t)((int32_t)esi % 5);
            e1 = (uint32_t)(((int32_t)esi / 5) * 5);
        } else {
            c1 = 0;
            e1 = esi;
        }
        c1 &= 0xffu;
        e1 &= 0x1fu;
        uint32_t thisPtr = GAME_VAR(uint32_t, 0x5f300c);
        uint32_t built = c1 | (flag << 9);
        built = (built << 5) | e1;
        built = (built << 1) | (side & 1u);
        uint16_t slot4 = (uint16_t)(built & 0xffffu);

        uint32_t r2 = CALL_CDECL(0x402460, ebp) & 0xffffu;
        CALL_THIS(0x41d160, thisPtr, r2, (uint32_t)&slot4);
        CALL_CDECL(0x5686e0, side, esi, (uint32_t)&slotA, flag);
        ptr = CALL_CDECL(0x5700f0, side, esi, 0);
        do_tail = 1;
    }

    if (do_tail) {
        uint8_t *pb = (uint8_t *)(0xa55d66u + side * 0xd44u);
        uint32_t b = *pb;
        uint32_t v = *(uint32_t *)ptr;
        *(uint32_t *)ptr = (v & 0x80ffffffu) | ((b & 0x7fu) << 24);
        *(uint16_t *)pb = (uint16_t)(*(uint16_t *)pb + 1u);
    }

    uint32_t eax = GAME_VAR(uint32_t, 0xa558ac) & ~0x4000u;
    GAME_VAR(uint32_t, 0xa558ac) = eax;
    return eax;
}
