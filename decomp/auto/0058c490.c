#include "../types/events.h"

/* the upper half of Ask_RunStep, read as the whole word: whose turn to draw it is */
static inline uint32_t MorphingJar_Player(void) { return GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8; }

/* Morphing Jar 2: targets[player] counts the monsters still to come, targets[2 + player] the places they took */
GAME_FN(0x58c490, CDECLCALL, uint16_t, Run_MorphingJar2, (Effect *effect)) {
    if (effect->negated)
        return 0;

    switch (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff) {
    case 0x78: {
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t player = (Duel_Phase & 1) ^ i;
            CALL(Field_ShuffleSetMonsters, player, effect->targets[2 + player]);
        }
        CALL(Trigger_Release);
        return 0;
    }

    case 0x7c: {
        uint32_t player = MorphingJar_Player();
        CALL(Deck_DiscardTop, player, 1, player != effect->player);
    }
    /* fall through */

    case 0x7b: {    /* this player is done: on to the other one */
        if (effect->targets[MorphingJar_Player()] == 0) {
            uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            uint16_t flipped = (uint16_t)(0x100 - (state & 0xff00));    /* the other player in the upper half */
            uint16_t new_state = (uint16_t)(flipped | (state & 0xff));
            uint8_t next = (uint8_t)(flipped >> 8);
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = new_state;
            Ask_RunCount = next;
            uint32_t other_turn = next != (Duel_Phase & 1);
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = new_state;
            return other_turn ? 0x7e : 0x78;
        }
        return 0x7e;
    }

    case 0x7d: {    /* special summon the monster that came off the deck */
        Card card;
        card.word = Run_Card;
        uint32_t owner = card.owner;
        uint32_t id = card.id;
        uint32_t player = MorphingJar_Player();
        uint32_t only_special = CALL(Card_IsSpecialSummonOnly, id);
        CALL(Summon_Special, owner, &Run_Card, only_special, 1, 0, PLACE_DECK, player);
        uint32_t zone = CALL(Field_FindFreeZone, owner);
        effect->targets[2 + owner] |= (uint16_t)(1u << (zone & 0x1f));
        return 0x7b;
    }

    case 0x7e: {    /* turn up the top card of the deck */
        uint32_t player = MorphingJar_Player();
        /* deck_count, read together with hand_count */
        if ((FIELD(uint16_t, &PLAYER_OF(player)->hand_count, 0) & 0xff00) == 0 || effect->targets[player] == 0)
            return 0x7b;

        Card *top = &PLAYER_OF(player)->deck[0];
        uint32_t id = top->id;
        uint32_t owner = top->owner;
        CALL(Event_ShowFlip, player, id);
        if (CALL(Hand_IsParasite, player, top) == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_TOP_CARD), kind, PLACE_DECK, 0);
        }
        CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 30, 0, 0);

        if (CALL(Card_IsMonster, id) != 0) {
            effect->targets[player] -= 1;
            if ((uint16_t)CALL(Card_Level, id) < 5
                && CALL(Player_CanSummonSpecially, player, id) != 0
                && (int32_t)CALL(Field_CountFreeZones, owner) > 0
                && (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) >> owner & 1) != 0) {
                CALL(Card_Copy, &Run_Card, top);
                return 0x7d;
            }
        }
        return 0x7c;
    }

    case 0x7f: {    /* start over with the turn player's deck */
        uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((Duel_Phase & 1) << 8 | (state & 0xff));
        effect->targets[2] = 0;
        effect->targets[3] = 0;
        /* bit n of Ask_CostStep: player n can special summon */
        uint8_t can_summon0 = (uint8_t)CALL(Player_CanSpecialSummon, 0);
        uint16_t can_summon1 = (uint16_t)CALL(Player_CanSpecialSummon, 1);
        /* the xor of the low byte with itself leaves can_summon0 there */
        uint16_t both = (uint16_t)(can_summon0 ^ GAME_VAR(uint8_t, ADDR(Ask_CostStep)) ^ Ask_CostStep);
        uint16_t target = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        both |= (uint16_t)((can_summon1 & 0x7f) << 1);
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = (uint32_t)target << 16 | both;
        CALL(Trigger_Hold);
        return 0x7e;
    }

    case 0x80: {  /* count the monsters, then send them all back */
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        /* per owner, the monsters that should come out of the deck again: no fusions or tokens */
        for (uint32_t player = 0; player < 2; player++) {
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Card card = PLACE_OF(player, place)->card;
                if (CALL(Card_IsMonster, card.id) == 0)
                    continue;
                if ((uint16_t)CALL(Card_Kind, card.id) >= KIND_INSECT_MONSTER_TOKEN
                    && (uint16_t)CALL(Card_Kind, card.id) <= KIND_SLIME_TOKEN)
                    continue;
                if (CALL(Card_IsFusion, card.id) == 0)
                    effect->targets[card.owner] += 1;
            }
        }
        CALL(Field_ReturnToDeckBy, effect, 0x1f001f);
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t player = (Duel_Phase & 1) ^ i;
            if (effect->targets[player] != 0)
                CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 1, 0, 0);
        }
        return 0x7f;
    }

    default:
        return 0;
    }
}
