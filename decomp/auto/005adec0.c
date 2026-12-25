#include "../decomp.h"

/* Decides whether a card effect/action can be used; returns 1/0 or the result of sub_5ae0a0 */
GAME_FN(0x5adec0, CDECLCALL, uint32_t, sub_5adec0, (uint32_t p, uint32_t slot)) {
    uint32_t side = p & 1;
    uint32_t off = slot * 0x90 + side * 0xd44;
    uint32_t id = FIELD(uint32_t, (uint8_t *)Place_Card, off) & 0xfff;
    uint16_t *flags = (uint16_t *)((uint8_t *)Place_Flags + off);
    uint32_t loc[3];
    uint32_t cid = CALL(Card_Kind, id) & 0xffff;
    int common = 0;

    if (cid <= 0x4db) {
        if (cid == 0x4db || cid == 0x2df || cid == 0x492) {
            if ((*(uint8_t *)flags & 2) == 0)
                return 1;
        }
    } else if (cid == 0x59e) {
        if (*(uint8_t *)flags & 2) {
            if (CALL(Field_CountMonsters, 1 - p) == 0) {
                if ((int32_t)CALL(Field_CountMonsters, p) > 1)
                    return 1;
            }
        }
    } else if (cid == 0x5e6) {
        if ((*(uint8_t *)flags & 2) == 0) {
            uint32_t any = 0;
            uint32_t other = ((uint32_t)-1 - p) & 1;
            uint8_t *q = (uint8_t *)Place_State + other * 0xd44;
            int i;
            for (i = 0; i < 5; i++) {
                if ((FIELD(uint32_t, q, -0x8c) & 0xfff) != 0 && (*q & 8) != 0)
                    any = 1;
                q += 0x90;
            }
            if (any) {
                q = (uint8_t *)Place_State + side * 0xd44;
                for (i = 0; i < 5; i++) {
                    if ((FIELD(uint32_t, q, -0x8c) & 0xfff) != 0 && (*q & 8) != 0)
                        any = 0;
                    q += 0x90;
                }
                if (any)
                    return 0;
            }
        }
    }
    (void)common;

    if (CALL(Card_IsSpecial_567620, id, 0xffffffff) != 0 && (*(uint8_t *)flags & 2) == 0)
        return 1;

    {
        uint16_t f = *flags;
        if (f & 2) {
            CALL(Monster_CalcStats, p, slot, (uint32_t)loc);
        } else {
            *flags = f | 2;
            CALL(Monster_CalcStats, p, slot, (uint32_t)loc);
            *flags &= 0xfffd;
        }
    }
    return CALL(sub_5ae0a0, p, loc[1], loc[2]);
}
