#include "../types/chain.h"

/* moves the low byte of Duel_PhaseStep, the substep, one forward */
static void next_end_substep(void)
{
    uint32_t substep = DUEL.battle_substep;
    Duel_PhaseStep ^= (uint16_t)(((substep + 1) ^ substep) & 0xff);
}

/* closes the battle phase, one state at a time */
GAME_FN(0x5a3af0, CDECLCALL, uint32_t, BattleStep_End, (uint32_t player))
{
    switch (DUEL.battle_substep) {
    case 0:
        CALL(Trigger_Post, DUEL.phase.player, TRIGGER_BATTLE_ENDS, 0);
        next_end_substep();
        return 0;

    case 1:
        /* Goblin Elite Attack Force goes into defense position */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                Place *spot = &PLAYERS[side & 1].places[place];
                uint32_t card = spot->card.id;

                if (CALL(Place_HasActive, side, place, KIND_GOBLIN_ELITE_ATTACK_FORCE) != 0) {
                    if (!spot->ready && !spot->defense) {
                        CALL(Event_ShowEffect, side, card, place);
                        CALL(Monster_SwitchPositionBy, side, place, 0, 0, 0);
                        CALL(Place_PostMarkDrop, side, place, KIND_GOBLIN_ELITE_ATTACK_FORCE, 1);
                        CALL(Event_AddLink, side, card, TABLE_SPOT(side & 0xff, place & 0xff), 0x2c);
                    }
                }
            }
        }
        next_end_substep();
        return 0;

    case 2:
        /* monsters marked by Sword of Dragon's Soul are destroyed */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (CALL(Place_HasMark, side, place, KIND_SWORD_OF_DRAGONS_SOUL) != 0) {
                    uint32_t shown = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
                    CALL(Event_ShowCard, side, shown);
                    uint32_t destroyer = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
                    CALL(Place_Destroy, side, place, 1, destroyer & 0xffff);
                }
            }
        }
        next_end_substep();
        return 0;

    case 3:
        /* a marked Maiden of Macabre puts the card of its mark back on the field, one at a time */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = i & 1;

            for (int place = 0; place < 5; ++place) {
                Place *spot = &PLAYERS[side].places[place];
                uint32_t card = spot->card.id;

                if ((CALL(Card_Kind, card) & 0xffff) != KIND_MAIDEN_OF_MACABRE || !spot->face_up)
                    continue;

                int32_t link = CALL(Place_FindMark, i, place, KIND_MAIDEN_OF_MACABRE);
                if (link < 0)
                    continue;

                uint16_t mark = *(uint16_t *)&PLAYERS[side].places[place].links[link];
                uint32_t owner = (mark >> 4) & 0xf;
                uint32_t serial = mark >> 8;

                int32_t zone = CALL(Field_FindFreeSpellZone, owner);
                uint32_t location = CALL(Card_FindLocation, serial);

                if (zone >= 0 && ((location >> 8) & 0xff) == PLACE_GRAVE) {
                    uint32_t to = TABLE_SPOT(owner, zone & 0xff);
                    uint32_t from = TABLE_SPOT(i & 0xff, place & 0xff);

                    CALL(Event_ShowEffect, i, card, place);
                    CALL(Event_PutOnField, location & 0xff, PLACE_GRAVE, serial, owner, zone, 1, 0);
                    CALL(Place_LinkCard, owner, to, from, LINK_EQUIP_MARK);
                    CALL(Place_PostMarkDrop, i, place, KIND_MAIDEN_OF_MACABRE, 0);
                    return 0;
                }
            }
        }
        next_end_substep();
        return 0;

    case 4:
        for (int i = 0; i < 2; ++i) {
            if (CALL(Player_HasMark, i, KIND_BRAIN_CRUSHER) != 0) {
                uint32_t card = CALL(Card_FromKind, KIND_BRAIN_CRUSHER);
                uint32_t desc = (card & 0xffff) | ((uint32_t)i << 31) | 0x005f0000;

                if (CALL(Effect_Queue, desc, 0, 0) != 0)
                    return 0;

                CALL(Player_DropMark, i, KIND_BRAIN_CRUSHER, 0);
                return 0;
            }
        }
        next_end_substep();
        return 0;

    case 5:
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (PLAYERS[side & 1].places[place].card.id != 0)
                    CALL(Place_PostMarkDrop, side, place, KIND_MAGIC_ARM_SHIELD, 1);
            }
        }
        next_end_substep();
        return 0;

    case 6: {
        /* the monsters marked by Magical Hats are destroyed together */
        uint32_t mask = 0;

        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (PLAYERS[side & 1].places[place].card.id != 0 &&
                    CALL(Place_HasMark, side, place, KIND_MAGICAL_HATS) != 0)
                    mask |= 1u << (((side << 4) + place) & 31);
            }
        }

        CALL(Field_Destroy, 1 - player, 0, mask);
        next_end_substep();
        return 0;
    }

    default:
        CALL(Player_DropMark, player, KIND_THE_DARK_DOOR, 1);

        /* Weather Report gives a second battle phase */
        if (CALL(Player_HasMark, player, KIND_WEATHER_REPORT) != 0) {
            CALL(Player_DropMark, player, KIND_WEATHER_REPORT, 1);
            DUEL.phase.word &= 0x00ff;
            Duel_PhaseStep &= 0xff00;
            return 0;
        }

        return 1;
    }
}
