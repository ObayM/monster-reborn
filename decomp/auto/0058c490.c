#include "../decomp.h"

/* Processes one step of a two-player item/command state machine and returns the next command opcode. */
GAME_FN(0x58c490, CDECLCALL, uint16_t, sub_58c490, (uint8_t *p)) {
    uint32_t op;

    if ((FIELD(uint8_t, p, 4) & 4) != 0) {
        return 0;
    }

    op = (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) & 0xff);
    switch (op) {
    case 0x78: {
        uint32_t i;
        for (i = 0; i < 2; i++) {
            uint32_t k = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1) ^ i;
            uint32_t v = (uint32_t)FIELD(uint16_t, p, 0xa + k * 2);
            CALL(Field_ShuffleSetMonsters, k, v);
        }
        CALL(Trigger_Release);
        return 0;
    }

    case 0x7c: {
        uint32_t hi = (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) >> 8);
        uint32_t neq = (uint32_t)(hi != (uint32_t)(FIELD(uint8_t, p, 2) & 1));
        CALL(Deck_DiscardTop, hi, 1, neq);
    }
    /* fall through */

    case 0x7b: {
        uint32_t hi = (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) >> 8);
        if (FIELD(uint16_t, p, 6 + hi * 2) == 0) {
            uint16_t oldw = GAME_VAR(uint16_t, Ask_RunStep);
            uint32_t hi2 = (uint32_t)(oldw >> 8);
            uint16_t tmp = (uint16_t)(hi2 * 0xffffff00u + 0x100u);
            uint16_t neww = (uint16_t)(tmp ^ (oldw & 0xff));
            uint8_t hb = (uint8_t)(tmp >> 8);
            uint32_t mismatch;

            GAME_VAR(uint16_t, Ask_RunStep) = neww;
            GAME_VAR(uint8_t, 0xa55c8b) = hb;
            mismatch = (uint32_t)(hb != (GAME_VAR(uint8_t, Duel_Phase) & 1));
            GAME_VAR(uint16_t, Ask_RunStep) = neww;
            return mismatch ? 0x7e : 0x78;
        }
        return 0x7e;
    }

    case 0x7d: {
        uint32_t item = (uint32_t)GAME_VAR(uint16_t, 0xa55c90);
        uint32_t idx = (item >> 12) & 1;
        uint32_t id = item & 0xfff;
        uint32_t hi = (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) >> 8);
        uint32_t r = CALL(Card_IsSpecialSummonOnly, id);
        uint8_t sh;

        CALL(Summon_Special, idx, 0xa55c90u, r, 1, 0, 0xd, hi);
        sh = (uint8_t)CALL(Field_FindFreeZone, idx);
        {
            uint16_t m = FIELD(uint16_t, p, 0xa + idx * 2);
            FIELD(uint16_t, p, 0xa + idx * 2) =
                (uint16_t)(m | (uint16_t)(1u << (sh & 0x1f)));
        }
        return 0x7b;
    }

    case 0x7e: {
        uint32_t idx = (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) >> 8);

        if ((FIELD(uint16_t, (uint8_t *)Player_HandCount, (idx & 1u) * 0xd44u) & 0xff00) != 0 &&
            FIELD(uint16_t, p, 6 + idx * 2) != 0) {
            uint32_t player = idx & 1u;
            uint32_t item_addr = Player_Deck + player * 0xd44u;
            uint32_t item = FIELD(uint32_t, (uint8_t *)item_addr, 0);
            uint32_t item_id = item & 0xfffu;
            uint32_t bit12 = (item >> 12) & 1u;
            uint32_t r;

            CALL(Event_ShowFlip, idx, item_id);
            r = CALL(Hand_IsParasite, idx, item_addr);
            if ((int32_t)r == 0) {
                uint32_t msg = CALL(Card_Kind, item_id);
                CALL(Event_Post, (idx != 0) ? 0x8020u : 0x20u, msg, 0xd, 0);
            }
            CALL(Event_Post, (idx != 0) ? 0x80f1u : 0xf1u, 0x1e, 0, 0);

            r = CALL(Card_IsMonster, item_id);
            if ((int32_t)r != 0) {
                uint16_t cnt = FIELD(uint16_t, p, 6 + idx * 2);
                uint16_t u5;
                FIELD(uint16_t, p, 6 + idx * 2) = (uint16_t)(cnt - 1);
                u5 = (uint16_t)CALL(Card_Level, item_id);

                if (u5 < 5u &&
                    (int32_t)CALL(Player_CanSummonSpecially, idx, item_id) != 0 &&
                    (int32_t)CALL(Field_CountFreeZones, bit12) > 0 &&
                    (((GAME_VAR(uint32_t, Ask_CostStep) >> (bit12 & 0x1f)) & 1u) != 0)) {
                    CALL(Card_Copy, 0xa55c90u, item_addr);
                    return 0x7d;
                }
            }
            return 0x7c;
        }
        return 0x7b;
    }

    case 0x7f: {
        uint16_t oldw = GAME_VAR(uint16_t, Ask_RunStep);
        uint8_t fl = GAME_VAR(uint8_t, Duel_Phase);
        uint8_t b3;
        uint16_t u5;
        uint8_t oldbyte;
        uint16_t oldlow;
        uint16_t high;
        uint16_t part;
        uint16_t low;

        GAME_VAR(uint16_t, Ask_RunStep) =
            (uint16_t)((((uint32_t)(fl & 1)) << 8) | (uint32_t)(oldw & 0xff));
        FIELD(uint16_t, p, 0xa) = 0;
        FIELD(uint16_t, p, 0xc) = 0;

        b3 = (uint8_t)CALL(Player_CanSpecialSummon, 0);
        u5 = (uint16_t)CALL(Player_CanSpecialSummon, 1);

        oldbyte = GAME_VAR(uint8_t, Ask_CostStep);
        oldlow = GAME_VAR(uint16_t, Ask_CostStep);
        high = GAME_VAR(uint16_t, Ask_TargetStep);

        part = (uint16_t)((uint16_t)b3 ^ (uint16_t)oldbyte);
        low = (uint16_t)(part ^ oldlow);
        low = (uint16_t)(low | (uint16_t)(((u5 & 0x7f) << 1)));

        GAME_VAR(uint32_t, Ask_CostStep) = ((uint32_t)high << 16) | (uint32_t)low;
        CALL(Trigger_Hold);
        return 0x7e;
    }

    case 0x80: {
        uint32_t pi;
        uint32_t i;

        FIELD(uint16_t, p, 6) = 0;
        FIELD(uint16_t, p, 8) = 0;

        for (pi = 0; pi < 2; pi++) {
            uint32_t base = Place_Card + (pi & 1u) * 0xd44u;
            uint32_t j;
            for (j = 0; j < 5; j++) {
                uint32_t addr = base + j * 0x90u;
                uint32_t item = FIELD(uint32_t, (uint8_t *)addr, 0);
                uint32_t id = item & 0xfffu;
                int32_t c = (int32_t)CALL(Card_IsMonster, id);

                if (c != 0) {
                    uint16_t q = (uint16_t)CALL(Card_Kind, id);
                    uint32_t ok;

                    if (q < 0x780u) {
                        ok = 1;
                    } else {
                        q = (uint16_t)CALL(Card_Kind, id);
                        ok = (0x783u < (uint32_t)q);
                    }

                    if (ok && (int32_t)CALL(Card_IsFusion, id) == 0) {
                        uint32_t b = (item >> 12) & 1u;
                        uint16_t cnt = FIELD(uint16_t, p, 6 + b * 2);
                        FIELD(uint16_t, p, 6 + b * 2) = (uint16_t)(cnt + 1);
                    }
                }
            }
        }

        CALL(Field_ReturnToDeckBy, (uint32_t)p, 0x1f001fu);

        for (i = 0; i < 2; i++) {
            uint32_t k = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1) ^ i;
            if (FIELD(uint16_t, p, 6 + k * 2) != 0) {
                uint32_t msg = (k != 0) ? 0x8060u : 0x60u;
                CALL(Event_Post, msg, 1, 0, 0);
            }
        }
        return 0x7f;
    }

    default:
        return 0;
    }
}
