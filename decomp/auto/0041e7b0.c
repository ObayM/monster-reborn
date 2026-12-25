#include "../decomp.h"

/* per-side refresh of slot objects: updates hand/field slot positions and flags */
GAME_FN(0x41e7b0, THISCALL, void, CardViews_LayOut, (uint8_t *self)) {
    uint32_t player;
    uint8_t *base = self;
    for (player = 0; player < 2; player++, base += 0x460) {
        uint32_t k;
        uint8_t *p;
        int32_t cnt;
        uint32_t idx, off;

        for (k = 12; (int32_t)k <= 15; k++) {
            uint8_t *slot = base + 0xd4 + (k - 12) * 16;
            uint8_t *obj = FIELD(uint8_t *, slot, 0);
            if (obj != NULL) {
                uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t *, obj, 0))[1], obj) & 0xff;
                if (r == 0) {
                    uint16_t tmp16;
                    uint16_t *rp = (uint16_t *)CALL(CardView_GetSpot, obj, &tmp16);
                    uint16_t v = *rp;
                    uint32_t flag;
                    uint32_t target;
                    uint8_t *mgr;
                    uint8_t *sub;
                    if (((v & 0x3e) == 0x1a) && ((v & 0x3fc0) != 0))
                        flag = 0;
                    else
                        flag = 1;
                    target = FIELD(uint32_t, FIELD(uint8_t *, slot, 0), 0x10);
                    mgr = (uint8_t *)CALL(CardViews_GetPile, player, k);
                    CALL_THIS(((uint32_t *)FIELD(uint32_t *, mgr, 0))[6], mgr, target, flag);
                    sub = slot - 4;
                    CALL_THIS(((uint32_t *)FIELD(uint32_t *, sub, 0))[1], sub);
                }
            }
        }

        cnt = 0x810;
        p = base + 0x14;
        do {
            uint8_t *o = FIELD(uint8_t *, p, 0);
            if (o != NULL) {
                if (FIELD(int32_t, o, 0x14) == 0x100)
                    FIELD(int32_t, o, 0xc) = 0x100;
                else
                    FIELD(int32_t, o, 0xc) = cnt;
            }
            cnt--;
            p += 0x10;
        } while (cnt > 0x800);

        idx = 0;
        off = 0;
        for (;;) {
            uint8_t *begin = FIELD(uint8_t *, base, 4);
            uint8_t *obj;
            uint32_t r;
            if (begin == NULL) break;
            if (!(idx < (uint32_t)((FIELD(int32_t, base, 8) - (int32_t)(uintptr_t)begin) >> 4))) break;
            obj = FIELD(uint8_t *, begin, off + 4);
            r = CALL_THIS(((uint32_t *)FIELD(uint32_t *, obj, 0))[1], obj) & 0xff;
            if (r != 0) {
                uint8_t *o2 = FIELD(uint8_t *, FIELD(uint8_t *, base, 4), off + 4);
                idx++;
                FIELD(uint32_t, o2, 0xc) = off + 0x800;
                off += 0x10;
            } else {
                uint8_t *o2, *o3;
                uint16_t tmp16, val;
                uint32_t cond;
                o2 = FIELD(uint8_t *, FIELD(uint8_t *, base, 4), off + 4);
                FIELD(uint32_t, o2, 0xc) = off + 0x200;
                o3 = FIELD(uint8_t *, FIELD(uint8_t *, base, 4), off + 4);
                val = *(uint16_t *)CALL(CardView_GetSpot, o3, &tmp16);
                if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                    cond = 1;
                } else {
                    uint32_t rr = CALL(Player_HandIsOpen, player);
                    cond = (rr != 0) ? 1 : 0;
                }
                if ((uint32_t)(val >> 15) != cond) {
                    uint8_t *o4;
                    val ^= 0x8000;
                    tmp16 = val;
                    o4 = FIELD(uint8_t *, FIELD(uint8_t *, base, 4), off + 4);
                    CALL(CardView_MoveTo, o4, &tmp16);
                }
                idx++;
                off += 0x10;
            }
        }
    }
}
