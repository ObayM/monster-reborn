#include "../decomp.h"

/* Ameba, Griggle and Ekibyo Drakmord */
GAME_FN(0x575570, CDECLCALL, void, Monster_ControlChanged, (uint32_t param_1, uint32_t param_2)) {
    uint32_t lo1 = param_1 & 0xff;
    uint32_t hi1 = (param_1 >> 8) & 0xff;
    uint32_t lo2 = param_2 & 0xff;
    uint32_t hi2 = (param_2 >> 8) & 0xff;
    uint32_t base;

    if (lo1 == lo2) return;

    base = hi1 * 0x90 + (lo1 & 1) * 0xd44;

    if ((*(uint8_t *)(ADDR(Place_Flags) + base) & 2) == 0) return;

    if (*(uint16_t *)(ADDR(Place_LinkCount) + base) != 0) {
        uint32_t i = 0;
        uint32_t ptr = base + ADDR(Place_LinkKind);
        do {
            uint16_t w = *(uint16_t *)(ptr - 0x40);
            uint32_t lo = w & 0xff;
            uint32_t hi = (w >> 8) & 0xff;
            uint32_t b = *(uint8_t *)ptr;

            if ((b & 0xf) == 1) {
                uint32_t idx = hi * 0x90 + (lo & 1) * 0xd44;
                uint32_t cid = *(uint16_t *)(ADDR(Place_Card) + idx) & 0xfff;
                if ((CALL(Card_Kind, cid) & 0xffff) == 0x60c) {
                    uint32_t ev = 0x8a | ((lo != 0) ? 0x8000 : 0);
                    CALL(Event_Post, ev, hi, 0, 0);
                }
            }
            i++;
            ptr += 2;
        } while ((int32_t)i < (int32_t)(uint32_t)*(uint16_t *)(ADDR(Place_LinkCount) + base));
    }

    {
        uint32_t cid = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
        uint32_t id = CALL(Card_Kind, cid) & 0xffff;

        if (id == 0x1e3) {
            uint32_t cid2, ev;
            if (hi2 >= 5) return;
            if ((*(uint8_t *)(ADDR(Place_FlagsHigh) + base) & 2) == 0) return;
            cid2 = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
            CALL(Event_ShowEffect, lo2, cid2, hi2);
            CALL(Player_TakeDamage, lo2, 2000);
            ev = 0x94 | ((lo2 != 0) ? 0x8000 : 0);
            CALL(Event_Post, ev, hi2, 0, 0);
        } else if (id == 0x222) {
            uint32_t cid2, ev;
            if (hi2 >= 5) return;
            if ((*(uint8_t *)(ADDR(Place_FlagsHigh) + base) & 2) == 0) return;
            cid2 = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
            CALL(Event_ShowEffect, lo2, cid2, hi2);
            CALL(Player_GainLife, lo1, 3000);
            ev = 0x94 | ((lo2 != 0) ? 0x8000 : 0);
            CALL(Event_Post, ev, hi2, 0, 0);
        }
    }
}
