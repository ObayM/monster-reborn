#include "../decomp.h"

/* run an action over a duelist's cards for side p (card scan with effect dispatch) */
GAME_FN(0x578860, CDECLCALL, void, sub_578860, (uint32_t p, int32_t count, int32_t flag)) {
    uint32_t cnt = GAME_VAR(uint8_t, Player_HandCount + (p & 1) * 3396);
    uint32_t pk = ((uint32_t)(uint8_t)(1 - (uint8_t)p) << 16) | (p & 0xff);
    uint32_t iv = CALL(Player_HasMark, p, 0x294);
    int bv = 0;
    if (count == 0) return;
    if (iv != 0) {
        uint32_t t = CALL(Card_FromKind, 0x294);
        CALL(Event_ShowCard, 1 - p, t);
    }
    if (count > 0) {
        uint32_t *cp = (uint32_t *)(Player_Deck + (p & 1) * 3396);
        uint32_t hi = (p != 0) ? 0x8000 : 0;
        do {
            int skip_inc = 0;
            uint32_t v;
            CALL(Event_Post, hi | 0x61, 1, 1, 0);
            v = *cp;
            if ((uint16_t)CALL(Card_Kind, v & 0xfff) == 0x2fa &&
                CALL(Hand_IsParasite, p, cp) != 0) {
                uint32_t w = *cp;
                uint32_t r = CALL(Effect_Queue,
                                        (w & 0xfff) | (p << 31) | 0x365f0000,
                                        ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2,
                                        pk);
                if (r == 0) {
                    uint32_t e = CALL(Hand_IsParasite, p, cp);
                    CALL(Event_PostFlag, p, 0xb, e - 1);
                }
            } else {
                if (flag == 0 && iv == 0) {
                    /* fallthrough to increment */
                } else {
                    uint32_t id = *cp & 0xfff;
                    uint32_t g;
                    CALL(Event_ShowFlip, p, id);
                    g = CALL(Card_Kind, id, cnt, 0);
                    CALL(Event_Post, hi | 0x1f, g, cnt, 0);
                    if (iv != 0 && CALL(Card_IsMonster, id) != 0 &&
                        (uint16_t)CALL(Card_Attack, id) >= 0x5dc) {
                        CALL(sub_579310, p, cnt, cp, 1);
                        skip_inc = 1;
                    } else if (flag != 0 && (uint16_t)CALL(Card_Type, id) == 0x16) {
                        CALL(Hand_Remove, p, cnt, cp, 1);
                        bv = 1;
                        skip_inc = 1;
                    }
                }
            }
            if (!skip_inc) cnt++;
            cp++;
            count--;
        } while (count != 0);
    }
    {
        uint32_t i = 5;
        uint32_t *sp = (uint32_t *)(SpellPlace_Card + ((0xffffffffu - p) & 1) * 3396);
        do {
            if ((uint16_t)CALL(Card_Kind, *sp & 0xfff) == 0x475) {
                uint32_t v = sp[0x23];
                uint32_t b6 = *(uint8_t *)((uint32_t)sp + 6);
                if (((b6 >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    uint32_t w = *sp;
                    uint32_t a0 = (((i & 0x1f) | 0x3620) << 16) |
                                  ((((uint32_t)0 - (p + 1)) << 31) & 0xb6200000u) |
                                  (w & 0xfff);
                    CALL(Effect_Queue, a0,
                               ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2,
                               pk);
                }
            }
            i++;
            sp += 0x24;
        } while ((int32_t)i < 10);
    }
    CALL(Trigger_Hold);
    CALL(sub_59d560, p);
    if (!bv) {
        CALL(Trigger_Post, GAME_VAR(uint8_t, Duel_Phase) & 1, 0x1b, pk);
    }
    CALL(Trigger_Release);
}
