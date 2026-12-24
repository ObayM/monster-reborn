#include "../decomp.h"

GAME_FN(0x5865c0, CDECLCALL, uint16_t, sub_5865c0_5865c0, (uint8_t *p)) {
    uint32_t w = (uint32_t)(*(uint16_t *)(p + 2));
    uint32_t esi = 1u - (w & 1u);
    if (*(uint8_t *)(p + 4) & 4u) {
        return 0;
    }
    uint32_t g = (uint32_t)(*(uint16_t *)0xa55c8a);
    uint32_t low = g & 0xffu;

    if (low == 0x7eu) {
        uint32_t al = (uint32_t)(uint8_t)(~((uint8_t)w) ^ *(uint8_t *)0xa577fa);
        al &= 1u;
        al = (al + 4u) & 0xfu;
        uint32_t a3 = (al << 4) | 3u;
        uint32_t a2 = (uint32_t)(*(uint16_t *)p);
        CALL_CDECL(0x579790, esi, a2, a3);
        return 0;
    }

    if (low == 0x7fu) {
        uint32_t a = esi & 1u;
        uint32_t idx0 = (g >> 8) & 0xffu;
        uint32_t cnt = (uint32_t)*(uint8_t *)(0xa55d68u + 0xd44u * a);
        if (idx0 >= cnt) {
            return 0x7eu;
        }
        uint32_t card = (uint32_t)(*(uint16_t *)(0xa56434u + 0xd44u * a + 4u * idx0)) & 0xfffu;
        CALL_CDECL(0x578430, esi, card);
        uint32_t idx1 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
        uint32_t id = CALL_CDECL(0x4022e0, card);
        uint32_t p1 = (esi ? 0x8000u : 0u) | 0x1fu;
        CALL_CDECL(0x5b9170, p1, id, idx1, 0u);
        uint32_t v = CALL_CDECL(0x4025d0, card);
        if ((uint16_t)v < 0x15u) {
            uint32_t v2 = CALL_CDECL(0x4027b0, card);
            if ((uint16_t)v2 >= 0x5dcu) {
                uint32_t idx2 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
                uint32_t r = CALL_CDECL(0x5700f0, esi, 0xbu, idx2);
                uint32_t idx3 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
                CALL_CDECL(0x579310, esi, idx3, r, 1u);
                return 0x7fu;
            }
        }
        uint32_t gg = (uint32_t)(*(uint16_t *)0xa55c8a);
        uint32_t hi = (gg & 0xff00u) + 0x100u;
        uint32_t lo = gg & 0xffu;
        *(uint16_t *)0xa55c8a = (uint16_t)(hi ^ lo);
        return 0x7fu;
    }

    if (low == 0x80u) {
        uint32_t a = esi & 1u;
        uint8_t *slot = (uint8_t *)(0xa55d7au + 0xd44u * a);
        for (uint32_t i = 0; i < 5u; i++) {
            uint32_t entry = (uint32_t)(*(uint16_t *)(slot - 6)) & 0xfffu;
            if (entry != 0) {
                uint32_t b = (uint32_t)(*slot);
                uint32_t b2 = (b >> 1) & 1u;
                uint32_t ww = (uint32_t)(*(uint16_t *)(p + 2));
                uint32_t p1 = ((ww & 1u) << 15) | 8u;
                CALL_CDECL(0x5b9170, p1, esi, i << 8, 0u);
                if (b2 == 0) {
                    CALL_CDECL(0x575160, esi, i, 1u);
                    CALL_CDECL(0x578430, esi, entry);
                    uint32_t ev = (esi ? 0x8000u : 0u) | 0xf1u;
                    CALL_CDECL(0x5b9170, ev, 0x1eu, 0u, 0u);
                    uint32_t v = CALL_CDECL(0x4027b0, entry);
                    if ((uint16_t)v < 0x5dcu) {
                        CALL_CDECL(0x575160, esi, i, 0u);
                    } else {
                        CALL_CDECL(0x577880, (uint32_t)p, esi, i);
                    }
                } else {
                    uint32_t v = CALL_CDECL(0x56f690, esi, i);
                    if ((int32_t)v >= 0x5dc) {
                        CALL_CDECL(0x577880, (uint32_t)p, esi, i);
                    }
                }
            }
            slot += 0x90;
        }
        *(uint16_t *)0xa55c8a = (uint16_t)((*(uint16_t *)0xa55c8a) & 0x00ffu);
        return 0x7fu;
    }

    return 0;
}
