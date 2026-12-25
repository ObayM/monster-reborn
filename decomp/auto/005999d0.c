#include "../types/cursor.h"

/* the low byte of from, where the player is */
#define SPELL_PLAYER(spell) (*(uint8_t *)&(spell)->from & 1u)

/* a tribute was given up: take its level off what is still needed */
static void Ritual_PayLevel(uint32_t level)
{
    int32_t left = (int32_t)Ask_RunCount - (int32_t)level;
    uint32_t cost = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
    uint32_t lowest = (int32_t)level < (int32_t)cost ? level : cost;
    Ask_RunCount = (uint8_t)(left < 0 ? 0 : left);
    GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = (uint8_t)lowest;
}

/* one step of a ritual summon: find the ritual monster in the hand, have the levels
 * paid with cards from the hand or the table, and start the special summon */
GAME_FN(0x5999d0, CDECLCALL, uint16_t, Run_Ritual, (Effect *spell))
{
    if (spell->negated)
        return 0;

    switch (Ask_RunStep) {
    case 0x63:
        CALL(Summon_SpecialAsk, SPELL_PLAYER(spell), ADDR(Run_Card), 1u, 1u, PLACE_HAND, Ritual_Picked);
        return 0x62;
    case 0x64: {
        /* look for the ritual's monster in the player's hand */
        uint32_t i = 0;
        uint32_t player = SPELL_PLAYER(spell);
        if (PLAYERS[player].hand_count == 0)
            return 0;
        do {
            uint32_t card = *(uint16_t *)&PLAYERS[player].hand[i];
            uint32_t kind = CALL(Card_Kind, card & 0xfff);
            uint32_t entry = CALL(Ritual_Find, (uint32_t)spell->id);
            if ((kind & 0xffff) == ((&Ritual_List)[entry] & 0x1fff)) {
                CALL(Card_Copy, ADDR(Run_Card), (uint32_t)&PLAYERS[SPELL_PLAYER(spell)].hand[i]);
                Ritual_Picked = i;
                return 0x63;
            }
            player = SPELL_PLAYER(spell);
            i++;
        } while (i < PLAYERS[player].hand_count);
        return 0;
    }
    case 0x78: {
        /* give up a card whose level helps pay: first in the hand, then a monster on the table */
        if (Ask_RunCount == 0)
            return 0x64;

        uint32_t player = SPELL_PLAYER(spell);
        uint32_t i = 0;
        if (PLAYERS[player].hand_count != 0) {
            do {
                uint32_t card = PLAYERS[player].hand[i].id;
                if (card != 0 && CALL(Ritual_CanPay, (uint32_t)spell, player, PLACE_HAND, i) != 0) {
                    Ritual_PayLevel(CALL(Card_Level, card) & 0xffff);
                    uint32_t paid = CALL(Card_At, SPELL_PLAYER(spell), PLACE_HAND, i);
                    CALL(Hand_SendToGrave, SPELL_PLAYER(spell), paid, 0u);
                    return 0x78;
                }
                player = SPELL_PLAYER(spell);
                i++;
            } while (i < PLAYERS[player].hand_count);
        }

        /* then the five monster places on the table */
        for (uint32_t zone = 0; zone < 5; zone++) {
            uint32_t table_player = SPELL_PLAYER(spell);
            uint32_t card = PLAYERS[table_player].places[zone].card.id;
            if (card != 0 && CALL(Ritual_CanPay, (uint32_t)spell, table_player, PLACE_MONSTER, zone) != 0) {
                Ritual_PayLevel(CALL(Card_Level, card) & 0xffff);
                CALL(Place_Tribute, SPELL_PLAYER(spell), zone);
                return 0x78;
            }
        }
        return 0x78;
    }
    case 0x80: {
        /* how many levels the ritual costs, and whether they can be paid at all */
        Ask_RunCount = 0;
        if (CALL(CanUse_Ritual, (uint32_t)spell, 0u, 0u) == 0)
            return 0;
        int32_t entry = (int32_t)CALL(Ritual_Find, (uint32_t)spell->id);
        if (entry < 0)
            return 0;
        if (CALL(Ritual_HasMonsterInHand, SPELL_PLAYER(spell), (uint32_t)entry) == 0)
            return 0;

        uint8_t levels = (uint8_t)(((&Ritual_List)[entry] >> 26) & 0x3f);
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 0xff;
        Ask_RunCount = levels;

        if ((((Duel_Seats >> 1) & 3u) >> SPELL_PLAYER(spell)) & 1u)
            return 0x78;

        CALL(Dialog_SetText, 0xcfu);
        CALL(Dialog_SetKind, DIALOG_RITUAL_LEVELS, (uint32_t)Ask_RunCount);
        return 0x64;
    }
    default:
        Ask_RunStep = 0;
        return 0;
    }
}
