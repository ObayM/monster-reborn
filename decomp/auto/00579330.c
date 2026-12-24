#include "../decomp.h"

/* card-effect handler: posts an event, then dispatches on the card id to update board/table state */
GAME_FN(0x579330, CDECLCALL, uint32_t, sub_579330,
        (uint32_t side, uint32_t a2, uint32_t a3, uint32_t *pcard, uint32_t a5))
{
    uint32_t id0;
    int32_t t;
    uint32_t bVar1;
    uint32_t bVar2;
    uint32_t id;

    id0 = (uint32_t)(*(volatile uint16_t *)pcard) & 0xfffu;

    t = (int32_t)CALL_CDECL(0x5699c0, 0x453u);
    bVar1 = (t > 0) ? 1u : 0u;

    if (bVar1) {
        bVar2 = 0u;
    } else {
        uint32_t v = CALL_CDECL(0x4022e0, id0) & 0xffffu;
        if (v < 0x780u) {
            bVar2 = 1u;
        } else {
            v = CALL_CDECL(0x4022e0, id0) & 0xffffu;
            bVar2 = (v <= 0x783u) ? 0u : 1u;
        }
    }

    {
        uint32_t p4 = (a5 != 0) ? 3u : 2u;
        uint32_t e1 = ((side != 0) ? 0x8000u : 0u) | 0x79u;
        uint32_t e2 = ((a2 & 0xffu) << 8) | (a3 & 0xffu);
        uint32_t e3 = bVar1 ? 0x10u : 1u;
        CALL_CDECL(0x5b9170, e1, e2, e3, p4);
    }

    if (bVar2) {
        uint32_t w = *(volatile uint32_t *)pcard;
        CALL_CDECL(0x59d6e0, (w >> 12) & 1u, 1u);
    }

    id = CALL_CDECL(0x4022e0, id0) & 0xffffu;

    if (id > 0x412u) {
        if (id == 0x4dau) goto check_bp;
        if (id != 0x5eau) goto done;
        {
            uint32_t w = *(volatile uint32_t *)pcard;
            uint32_t bit = (w >> 12) & 1u;
            uint32_t val;
            if (side != bit) goto done;
            if (!bVar2) goto done;
            if (a5 == 0u) goto done;
            val = bit + ((w >> 24) & 0x7fu) * 2u;
            if (CALL_CDECL(0x56b440, id0 & 0xffffu, val) != 0) goto done;
        }
        {
            uint32_t w2 = *(volatile uint32_t *)pcard;
            uint16_t w2lo = *(volatile uint16_t *)pcard;
            uint32_t lo = (uint32_t)w2lo & 0xfffu;
            uint32_t val2 = ((w2 >> 12) & 1u) + ((w2 >> 24) & 0x7fu) * 2u;
            CALL_CDECL(0x5783c0, side, 0xeu, lo, val2);
        }
        {
            uint32_t w3 = *(volatile uint32_t *)pcard;
            uint16_t w3lo = *(volatile uint16_t *)pcard;
            uint32_t lo3 = (uint32_t)w3lo & 0xfffu;
            uint32_t dl = (((w3 >> 24) & 0x7fu) * 2u + ((w3 >> 12) & 1u)) & 0xffu;
            CALL_CDECL(0x579790, side, lo3, (dl << 8) | 3u);
        }
        goto done;
    }

    if (id == 0x412u || id == 0x1deu) goto check_bp;

    if (id == 0xc6u) {
        if (!bVar1 && a5 != 0u && a2 == 0xdu) goto emit_word;
        goto done;
    }

    if (id != 0x3bau) goto done;

    {
        volatile uint32_t *slot_outer = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x1c);
        volatile uint32_t *slot_ptr = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t outer = 0u;
        *slot_outer = 0u;
        for (;;) {
            uint32_t u = (outer == 0u) ? side : (1u - side);
            uint32_t base = (u & 1u) * 0xd44u;
            uint32_t flag_addr = 0x00a55d7au + base + outer * 0x90u;
            int32_t j;
            *slot_ptr = flag_addr;
            for (j = 0; j < 5; j++) {
                uint32_t word_addr = 0x00a55d74u + base + (uint32_t)j * 0x90u;
                uint32_t flagp = *slot_ptr;
                uint16_t cw16 = *(volatile uint16_t *)(uintptr_t)word_addr;
                uint32_t cid = (uint32_t)cw16 & 0xfffu;
                if ((*(volatile uint8_t *)(uintptr_t)flagp & 2u) != 0) {
                    if (CALL_CDECL(0x5675f0, cid) != 0) {
                        uint32_t cw32 = *(volatile uint32_t *)(uintptr_t)word_addr;
                        uint32_t val = ((cw32 >> 12) & 1u) + ((cw32 >> 24) & 0x7fu) * 2u;
                        if (CALL_CDECL(0x56b440, cid, val) == 0) {
                            CALL_CDECL(0x577840, u, (uint32_t)j, a5, 0u);
                        }
                    }
                }
            }
            outer = *slot_outer;
            outer = outer + 1u;
            *slot_outer = outer;
            if (!((int32_t)outer < 2)) break;
        }
    }
    goto done;

check_bp:
    if (bVar1) goto done;

emit_word:
    {
        uint32_t w = *(volatile uint32_t *)pcard;
        uint32_t arg1 = ((w & 0xfffff7c9u) << 19) | (id0 & 0xffffu) | 0x3e4e0000u;
        uint32_t arg2 = ((w >> 12) & 1u) + ((w >> 24) & 0x7fu) * 2u;
        CALL_CDECL(0x5ba490, arg1, arg2, 0u);
    }

done:
    {
        uint32_t w = *(volatile uint32_t *)pcard;
        uint32_t val = (((w >> 12) & 1u) + ((w >> 24) & 0x7fu) * 2u) & 0xffffu;
        uint32_t c = (uint32_t)GAME_VAR(uint8_t, 0x00a577fa) & 1u;
        uint32_t hi = ((int32_t)a5 > 0) ? 1u : 0u;
        return (uint32_t)CALL_CDECL(0x598590, c, 0x1fu, val | (hi << 16));
    }
}
