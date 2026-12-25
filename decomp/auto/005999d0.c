#include "../decomp.h"

/* step of a small battle/action state machine; advances on cards drawn from per-player tables */
typedef struct {
    uint16_t id;    /* 0x00 */
    uint8_t  unk2;  /* 0x02 */
    uint8_t  unk3;  /* 0x03 */
    uint8_t  unk4;  /* 0x04 */
} Sub_5999d0_Arg;
_Static_assert(offsetof(Sub_5999d0_Arg, id) == 0 &&
               offsetof(Sub_5999d0_Arg, unk2) == 2 &&
               offsetof(Sub_5999d0_Arg, unk4) == 4, "Sub_5999d0_Arg");

GAME_FN(0x5999d0, CDECLCALL, uint16_t, Run_Ritual, (Sub_5999d0_Arg *self)) {
    if (self->unk4 & 4) return 0;

    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 99: {
        uint32_t player = self->unk2 & 1;
        CALL(Summon_SpecialAsk, player, 0xa55c90u, 1u, 1u, 0xbu,
                   (uint32_t)GAME_VAR(uint32_t, 0xa53750));
        return 0x62;
    }
    case 100: {
        uint32_t p, i, count, cid, idx, data, src;
        uint16_t card;
        p = self->unk2 & 1;
        i = 0;
        count = *(uint8_t *)(Player_HandCount + 0xd44u * p);
        if (count == 0) return 0;
        do {
            card = *(uint16_t *)(Player_Hand + 4u * (i + 0x351u * p));
            cid = CALL(Card_Kind, (uint32_t)(card & 0xfff));
            idx = CALL(Ritual_Find, (uint32_t)self->id);
            data = ((uint32_t *)0x5ed060u)[idx] & 0x1fff;
            if ((cid & 0xffff) == data) {
                p = self->unk2 & 1;
                src = Player_Hand + 4u * (i + 0x351u * p);
                CALL(Card_Copy, 0xa55c90u, src);
                GAME_VAR(uint32_t, 0xa53750) = i;
                return 0x63;
            }
            p = self->unk2 & 1;
            i++;
            count = *(uint8_t *)(Player_HandCount + 0xd44u * p);
        } while (i < count);
        return 0;
    }
    case 0x78: {
        uint32_t p, i, count, found, found_i, card_found;
        uint32_t k, off;

        if (GAME_VAR(uint8_t, Ask_RunCount) == 0) return 0x64;

        found = 0;
        found_i = 0;
        card_found = 0;
        p = self->unk2 & 1;
        i = 0;
        count = *(uint8_t *)(Player_HandCount + 0xd44u * p);
        if (count != 0) {
            do {
                uint32_t card = *(uint16_t *)(Player_Hand + 4u * (i + 0x351u * p)) & 0xfff;
                if (card != 0) {
                    if (CALL(Ritual_CanPay, (uint32_t)self, p, 0xbu, i) != 0) {
                        found = 1;
                        found_i = i;
                        card_found = card;
                        break;
                    }
                }
                p = self->unk2 & 1;
                i++;
                count = *(uint8_t *)(Player_HandCount + 0xd44u * p);
            } while (i < count);
        }

        if (found) {
            uint32_t u = CALL(Card_Level, card_found) & 0xffff;
            uint32_t diff = (uint32_t)GAME_VAR(uint8_t, Ask_RunCount) - u;
            uint32_t clamp = ((int32_t)diff < 0) ? 0 : diff;
            uint32_t c_low = GAME_VAR(uint8_t, Ask_CostStep);
            uint32_t minv = ((int32_t)u < (int32_t)c_low) ? u : c_low;
            uint32_t res;
            GAME_VAR(uint8_t, Ask_RunCount) = (uint8_t)clamp;
            GAME_VAR(uint8_t, Ask_CostStep) = (uint8_t)minv;
            p = self->unk2 & 1;
            res = CALL(Card_At, p, 0xbu, found_i);
            CALL(Hand_SendToGrave, self->unk2 & 1u, res, 0u);
            return 0x78;
        }

        k = 0;
        off = 0;
        for (;;) {
            uint32_t p2 = self->unk2 & 1;
            uint32_t card2 = *(uint16_t *)(Place_Card + off + 0xd44u * p2) & 0xfff;
            if (card2 != 0) {
                if (CALL(Ritual_CanPay, (uint32_t)self, p2, 0u, k) != 0) {
                    uint32_t u = CALL(Card_Level, card2) & 0xffff;
                    uint32_t diff = (uint32_t)GAME_VAR(uint8_t, Ask_RunCount) - u;
                    uint32_t clamp = ((int32_t)diff < 0) ? 0 : diff;
                    uint32_t c_low = GAME_VAR(uint8_t, Ask_CostStep);
                    uint32_t minv = ((int32_t)u < (int32_t)c_low) ? u : c_low;
                    GAME_VAR(uint8_t, Ask_RunCount) = (uint8_t)clamp;
                    GAME_VAR(uint8_t, Ask_CostStep) = (uint8_t)minv;
                    CALL(Place_Tribute, self->unk2 & 1u, k);
                    return 0x78;
                }
            }
            off += 0x90;
            k++;
            if (off >= 0x2d0) break;
        }
        return 0x78;
    }
    case 0x80: {
        int32_t idx;
        uint32_t player, cd, a, v, bit;
        uint8_t cl;

        GAME_VAR(uint8_t, Ask_RunCount) = 0;
        if (CALL(CanUse_Ritual, (uint32_t)self, 0u, 0u) == 0) return 0;
        idx = (int32_t)CALL(Ritual_Find, (uint32_t)self->id);
        if (idx < 0) return 0;
        player = self->unk2 & 1;
        if (CALL(Ritual_HasMonsterInHand, player, (uint32_t)idx) == 0) return 0;

        cd = ((uint32_t *)0x5ed060u)[idx];
        cl = (uint8_t)((cd >> 26) & 0x3f);
        GAME_VAR(uint8_t, Ask_CostStep) = 0xff;
        GAME_VAR(uint8_t, Ask_RunCount) = cl;

        a = GAME_VAR(uint8_t, Duel_Seats);
        v = (a >> 1) & 3u;
        bit = (v >> (self->unk2 & 1u)) & 1u;
        if (bit) return 0x78;

        CALL(Dialog_SetText, 0xcfu);
        CALL(Dialog_SetKind, 9u, (uint32_t)GAME_VAR(uint8_t, Ask_RunCount));
        return 0x64;
    }
    default:
        GAME_VAR(uint8_t, Ask_RunStep) = 0;
        return 0;
    }
}
