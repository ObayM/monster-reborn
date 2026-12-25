#include "../decomp.h"

/* checks whether a card can be played/summoned (cost and limit checks), then calls the action routine at Effect_CanActivate */
GAME_FN(0x57eac0, CDECLCALL, uint32_t, Card_TryPlay, (uint16_t *p2, uint16_t *p3)) {
    uint32_t v = p2[1];
    uint32_t side = ((v >> 14) & 1) ^ (v & 1);
    uint32_t flag = (((v & 0xff) & 0x3e) == 0x16) ? 1 : 0;
    uint32_t id = CALL(Card_Kind, (uint32_t)p2[0]) & 0xffff;
    if (id != 0x51 && id != 0x186) {
        if (CALL(Card_IsProhibited, (uint32_t)p2[0], (uint32_t)((p2[2] >> 5) & 0xff)) != 0) {
            if (side == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
                CALL(Hint_Set, 0x10);
            }
            return 0;
        }
    }
    {
        uint32_t r = CALL(Card_Type, (uint32_t)p2[0]) & 0xffff;
        int blocked = 0;
        if (r == 0x15 && CALL(Field_CountActiveBoth, 0x2ef) != 0) {
            blocked = 1;
        } else if (CALL(Card_HasFlipEffect, (uint32_t)p2[0], 0xffffffffu) != 0 &&
                   CALL(Field_CountActiveBoth, 0x5fa) != 0) {
            blocked = 1;
        }
        if (blocked) {
            if (side == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
                CALL(Hint_Set, 0x14);
            }
            return 0;
        }
    }
    if (p3) {
        int32_t a = (int32_t)CALL(Card_SpellSpeed, (uint32_t)p2[0]);
        int32_t b = (int32_t)CALL(Card_SpellSpeed, (uint32_t)p3[0]);
        if (a < b) return 0;
    }
    {
        int32_t cost = (int32_t)CALL(Card_GetValue, side, (uint32_t)p2[0]);
        if (flag) {
            int32_t m = (int32_t)CALL(Field_CountActiveBoth, 0x436);
            cost = cost + m * 500;
        }
        {
            uint32_t lim = GAME_VAR(uint16_t, Player_LifePoints + (side & 1) * 0xd44);
            if ((int32_t)lim <= cost) {
                if (side == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
                    CALL(Hint_Set, 0x17);
                }
                return 0;
            }
        }
    }
    return CALL(Effect_CanActivate, p2, p3, flag);
}
