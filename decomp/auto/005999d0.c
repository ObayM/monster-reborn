#include "../types/cursor.h"

/* one step of a ritual summon: find the ritual monster in the hand, have the levels
 * paid with cards from the hand or the table, and start the special summon */
typedef struct {
    uint16_t id;        /* 0x00  the ritual spell */
    uint8_t player;     /* 0x02  bit 0: whose hand and monsters pay for it */
    uint8_t unknown3;   /* 0x03 */
    uint8_t flags;      /* 0x04  bit 2: the ritual is called off */
} RitualSpell;
_Static_assert(offsetof(RitualSpell, id) == 0 && offsetof(RitualSpell, player) == 2 &&
               offsetof(RitualSpell, flags) == 4, "RitualSpell");

GAME_FN(0x5999d0, CDECLCALL, uint16_t, Run_Ritual, (RitualSpell *spell)) {
    if (spell->flags & 4) return 0;

    switch (Ask_RunStep) {
    case 0x63: {
        uint32_t player = spell->player & 1;
        CALL(Summon_SpecialAsk, player, ADDR(Run_Card), 1u, 1u, PLACE_HAND,
                   (uint32_t)Ritual_Picked);
        return 0x62;
    }
    case 0x64: {
        /* look for the ritual's monster in the player's hand */
        uint32_t player, index, count, kind, entry_index, monster, hand_card;
        uint16_t card;
        player = spell->player & 1;
        index = 0;
        count = *(uint8_t *)(ADDR(Player_HandCount) + 0xd44u * player);
        if (count == 0) return 0;
        do {
            card = *(uint16_t *)(ADDR(Player_Hand) + 4u * (index + 0x351u * player));
            kind = CALL(Card_Kind, (uint32_t)(card & 0xfff));
            entry_index = CALL(Ritual_Find, (uint32_t)spell->id);
            monster = ((uint32_t *)ADDR(Ritual_List))[entry_index] & 0x1fff;
            if ((kind & 0xffff) == monster) {
                player = spell->player & 1;
                hand_card = ADDR(Player_Hand) + 4u * (index + 0x351u * player);
                CALL(Card_Copy, ADDR(Run_Card), hand_card);
                Ritual_Picked = index;
                return 0x63;
            }
            player = spell->player & 1;     /* the calls may have changed the effect */
            index++;
            count = *(uint8_t *)(ADDR(Player_HandCount) + 0xd44u * player);
        } while (index < count);
        return 0;
    }
    case 0x78: {
        /* give up a card whose level helps pay: first in the hand, then a monster on the table */
        uint32_t player, index, count, found, found_index, found_card;
        uint32_t zone, offset;

        if (Ask_RunCount == 0) return 0x64;

        found = 0;
        found_index = 0;
        found_card = 0;
        player = spell->player & 1;
        index = 0;
        count = *(uint8_t *)(ADDR(Player_HandCount) + 0xd44u * player);
        if (count != 0) {
            do {
                uint32_t card = *(uint16_t *)(ADDR(Player_Hand) + 4u * (index + 0x351u * player)) & 0xfff;
                if (card != 0) {
                    if (CALL(Ritual_CanPay, (uint32_t)spell, player, PLACE_HAND, index) != 0) {
                        found = 1;
                        found_index = index;
                        found_card = card;
                        break;
                    }
                }
                player = spell->player & 1;
                index++;
                count = *(uint8_t *)(ADDR(Player_HandCount) + 0xd44u * player);
            } while (index < count);
        }

        if (found) {
            uint32_t level = CALL(Card_Level, found_card) & 0xffff;
            uint32_t left = (uint32_t)Ask_RunCount - level;
            uint32_t remaining = ((int32_t)left < 0) ? 0 : left;
            uint32_t cost_step = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
            uint32_t lowest = ((int32_t)level < (int32_t)cost_step) ? level : cost_step;
            uint32_t hand_card;
            Ask_RunCount = (uint8_t)remaining;
            GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = (uint8_t)lowest;
            player = spell->player & 1;
            hand_card = CALL(Card_At, player, PLACE_HAND, found_index);
            CALL(Hand_SendToGrave, spell->player & 1u, hand_card, 0u);
            return 0x78;
        }

        /* then the five monster places on the table */
        zone = 0;
        offset = 0;
        for (;;) {
            uint32_t table_player = spell->player & 1;
            uint32_t card = *(uint16_t *)(ADDR(Place_Card) + offset + 0xd44u * table_player) & 0xfff;
            if (card != 0) {
                if (CALL(Ritual_CanPay, (uint32_t)spell, table_player, PLACE_MONSTER, zone) != 0) {
                    uint32_t level = CALL(Card_Level, card) & 0xffff;
                    uint32_t left = (uint32_t)Ask_RunCount - level;
                    uint32_t remaining = ((int32_t)left < 0) ? 0 : left;
                    uint32_t cost_step = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
                    uint32_t lowest = ((int32_t)level < (int32_t)cost_step) ? level : cost_step;
                    Ask_RunCount = (uint8_t)remaining;
                    GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = (uint8_t)lowest;
                    CALL(Place_Tribute, spell->player & 1u, zone);
                    return 0x78;
                }
            }
            offset += 0x90;
            zone++;
            if (offset >= 0x2d0) break;
        }
        return 0x78;
    }
    case 0x80: {
        /* how many levels the ritual costs, and whether they can be paid at all */
        int32_t entry_index;
        uint32_t player, entry, seats, computers, is_computer;
        uint8_t levels;

        Ask_RunCount = 0;
        if (CALL(CanUse_Ritual, (uint32_t)spell, 0u, 0u) == 0) return 0;
        entry_index = (int32_t)CALL(Ritual_Find, (uint32_t)spell->id);
        if (entry_index < 0) return 0;
        player = spell->player & 1;
        if (CALL(Ritual_HasMonsterInHand, player, (uint32_t)entry_index) == 0) return 0;

        entry = ((uint32_t *)ADDR(Ritual_List))[entry_index];
        levels = (uint8_t)((entry >> 26) & 0x3f);
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 0xff;
        Ask_RunCount = levels;

        seats = Duel_Seats;
        computers = (seats >> 1) & 3u;
        is_computer = (computers >> (spell->player & 1u)) & 1u;
        if (is_computer) return 0x78;

        CALL(Dialog_SetText, 0xcfu);
        CALL(Dialog_SetKind, DIALOG_RITUAL_LEVELS, (uint32_t)Ask_RunCount);
        return 0x64;
    }
    default:
        Ask_RunStep = 0;
        return 0;
    }
}
