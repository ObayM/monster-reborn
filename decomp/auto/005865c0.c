#include "../decomp.h"

GAME_FN(0x5865c0, CDECLCALL, uint16_t, Run_CrushCard, (uint8_t *p)) {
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
        CALL(Player_AddMark, esi, a2, a3);
        return 0;
    }

    if (low == 0x7fu) {
        uint32_t a = esi & 1u;
        uint32_t idx0 = (g >> 8) & 0xffu;
        uint32_t cnt = (uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + 0xd44u * a);
        if (idx0 >= cnt) {
            return 0x7eu;
        }
        uint32_t card = (uint32_t)(*(uint16_t *)(ADDR(Player_Hand) + 0xd44u * a + 4u * idx0)) & 0xfffu;
        CALL(Event_ShowFlip, esi, card);
        uint32_t idx1 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
        uint32_t id = CALL(Card_Kind, card);
        uint32_t p1 = (esi ? 0x8000u : 0u) | 0x1fu;
        CALL(Event_Post, p1, id, idx1, 0u);
        uint32_t v = CALL(Card_Type, card);
        if ((uint16_t)v < 0x15u) {
            uint32_t v2 = CALL(Card_Attack, card);
            if ((uint16_t)v2 >= 0x5dcu) {
                uint32_t idx2 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
                uint32_t r = CALL(Card_At, esi, 0xbu, idx2);
                uint32_t idx3 = ((uint32_t)(*(uint16_t *)0xa55c8a) >> 8) & 0xffu;
                CALL(Hand_DestroyCard, esi, idx3, r, 1u);
                return 0x7fu;
            }
        }
        uint32_t gg = (uint32_t)(*(uint16_t *)0xa55c8a);
        uint32_t hi = (gg & 0xff00u) + 0x100u;
        uint32_t lo = gg & 0xffu;
        *(uint16_t *)ADDR(Ask_RunStep) = (uint16_t)(hi ^ lo);
        return 0x7fu;
    }

    if (low == 0x80u) {
        uint32_t a = esi & 1u;
        uint8_t *slot = (uint8_t *)(ADDR(Place_Flags) + 0xd44u * a);
        for (uint32_t i = 0; i < 5u; i++) {
            uint32_t entry = (uint32_t)(*(uint16_t *)(slot - 6)) & 0xfffu;
            if (entry != 0) {
                uint32_t b = (uint32_t)(*slot);
                uint32_t b2 = (b >> 1) & 1u;
                uint32_t ww = (uint32_t)(*(uint16_t *)(p + 2));
                uint32_t p1 = ((ww & 1u) << 15) | 8u;
                CALL(Event_Post, p1, esi, i << 8, 0u);
                if (b2 == 0) {
                    CALL(Place_Reveal, esi, i, 1u);
                    CALL(Event_ShowFlip, esi, entry);
                    uint32_t ev = (esi ? 0x8000u : 0u) | 0xf1u;
                    CALL(Event_Post, ev, 0x1eu, 0u, 0u);
                    uint32_t v = CALL(Card_Attack, entry);
                    if ((uint16_t)v < 0x5dcu) {
                        CALL(Place_Reveal, esi, i, 0u);
                    } else {
                        CALL(Place_DestroyBy, (uint32_t)p, esi, i);
                    }
                } else {
                    uint32_t v = CALL(Monster_Attack, esi, i);
                    if ((int32_t)v >= 0x5dc) {
                        CALL(Place_DestroyBy, (uint32_t)p, esi, i);
                    }
                }
            }
            slot += 0x90;
        }
        *(uint16_t *)ADDR(Ask_RunStep) = (uint16_t)((*(uint16_t *)0xa55c8a) & 0x00ffu);
        return 0x7fu;
    }

    return 0;
}
