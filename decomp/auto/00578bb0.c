#include "../decomp.h"

/* applies a batch of card-slot effects for player param_1: clamps the count, posts an event,
   may emit a card-ping per slot, then redistributes the per-player counters */
GAME_FN(0x578bb0, CDECLCALL, void, sub_578bb0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t sel = param_1 & 1;
    uint32_t off = sel * 0xd44u;
    int32_t cnt = (int32_t)param_2;
    int32_t limit = (int32_t)(*(uint16_t *)((uint8_t *)Player_HandCount + off) >> 8);
    if (cnt >= limit) {
        cnt = limit;
    }
    if (CALL(Field_CountActiveBoth, 0x453) != 0) {
        CALL(Event_Post_578b80, param_1, (uint32_t)cnt);
        return;
    }
    uint32_t flags = ((param_1 != 0) ? 0x8000u : 0u) | 0x62u;
    CALL(Event_Post_5b9170, flags, (uint32_t)cnt, 0, param_3);
    int32_t moved = 0;
    if (cnt > 0) {
        uint32_t *p = (uint32_t *)((uint8_t *)Player_Deck + off);
        int32_t n = cnt;
        do {
            uint32_t v = *p;
            moved += (int32_t)(((v >> 12) & 1) ^ param_1);
            uint32_t id = CALL(Card_Kind, v & 0xfff) & 0xffff;
            int doEvt = 0;
            if (id > 0x412) {
                if (id == 0x4da) doEvt = 1;
            } else if (id == 0x412) {
                doEvt = 1;
            } else if (id == 0xc6) {
                doEvt = (param_3 != 0);
            } else if (id == 0x1de) {
                doEvt = 1;
            }
            if (doEvt) {
                uint32_t w = *p;
                uint32_t a1 = (w & 0xfff) | (param_1 << 31) | 0x3a4e0000u;
                uint32_t a2 = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                CALL(sub_5ba490, a1, a2, 0);
            }
            p++;
            n--;
        } while (n != 0);
    }
    cnt -= moved;
    CALL(sub_59d6e0, param_1, (uint32_t)cnt);
    CALL(sub_59d6e0, 1 - param_1, (uint32_t)moved);
    CALL(sub_598590, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1), 0x1d, 0);
}
