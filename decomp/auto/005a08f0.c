#include "../types/duel.h"

/* builds the 20-byte message sent via Effect_CanUseFaceUp: an Effect for the lasting part of the card
 * lying in this place, by_other: the other player is the one turning it up */
static void BuildFaceUpMessage(uint8_t *message, uint32_t card, uint32_t side, int32_t row,
    uint32_t card_word, int by_other) {
    uint32_t i;
    uint16_t word2;
    for (i = 0; i < 20; i++) message[i] = 0;
    word2 = (uint16_t)((((uint32_t)(row + 5) << 1) & 0x3e) ^ ((side & 1) | (by_other ? 0x4000 : 0)));
    word2 |= 0x1000;                                /* part 1: the card's lasting effect */
    FIELD(uint16_t, message, 0) = (uint16_t)card;   /* Effect.id */
    FIELD(uint16_t, message, 2) = word2;            /* player, place, by_other */
    FIELD(uint16_t, message, 4) = (uint16_t)((((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) << 5);
}

/* which actions the menu offers for the spell or trap card in this spell row, bit 3 (8) is activating it */
GAME_FN(0x5a08f0, CDECLCALL, uint16_t, Spell_GetActions, (uint32_t card, uint32_t side, int32_t row)) {
    uint32_t result = 0;
    /* the card's place, reached as PLACE_OF(side, row + 5) */
    uint8_t *place = (uint8_t *)(ADDR(SpellPlace_Card) + (uint32_t)row * 0x90 + (side & 1) * 0xd44);
    uint32_t card_word = *(uint32_t *)place;
    uint8_t message[20];
    uint32_t r;

    if (GAME_VAR(int32_t, ADDR(Cursor_Place)) <= 10) {
        r = CALL(Card_IsProhibited, card & 0xffff, ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2);
        if (r != 0) {
            if (side == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x10);
            }
            return 0;
        }
    }

    if (side == ((uint32_t)(uint8_t)~Duel_Seats & 1)) {
        if (CALL(Card_IsMonster, card) == 0 && (place[6] & 2) != 0 &&      /* face up */
            CALL(Card_IsInSet, card & 0xffff) != 0) {
            BuildFaceUpMessage(message, card, side, row, *(uint32_t *)place, 1);
            CALL(Hint_Set, 4);
            if (CALL(Effect_CanUseFaceUp, message, 0) != 0) return 8;
            return 0;
        }
        return 0;
    }

    r = CALL(Card_Type, card) & 0xffff;
    if (r == TYPE_TRAP) {
        if ((place[6] & 2) == 0) {                                         /* still face down */
            CALL(Hint_Set, 4);
            if ((place[7] & 4) == 0) {                                     /* may_use */
                CALL(Hint_Set, 1);
                goto done;
            }
            goto try_use_set;
        }
        if (CALL(Card_IsMonster, card) != 0) goto done;
        if (CALL(Card_HasFieldEffect, card & 0xffff) == 0) goto done;
        BuildFaceUpMessage(message, card, side, row, *(uint32_t *)place, 0);
        CALL(Hint_Set, 4);
        if (CALL(Effect_CanUseFaceUp, message, 0) != 0) result = 8;
    } else if (r == TYPE_SPELL) {
        uint32_t quick_play;
        uint16_t phase, phase_bits;
        if ((place[6] & 2) != 0) {                                         /* face up */
            if (CALL(Card_IsMonster, card) != 0) goto done;
            if (CALL(Card_HasFieldEffect, card & 0xffff) == 0) goto done;
            CALL(Hint_Set, 4);
            if (CALL(Place_CanUseFaceUp, side, (uint32_t)(row + 5), card & 0xffff) != 0) result = 8;
            goto done;
        }
        CALL(Hint_Set, 4);
        if ((place[7] & 4) == 0) goto done;                                /* may_use */
        quick_play = ((CALL(Card_SpellIcon, card) & 0xffff) == 5) ? 1 : 0; /* quick-play spell */
        phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        phase_bits = phase & 0xe;
        if ((phase_bits == 4 || phase_bits == 8) && (((uint8_t)phase ^ Duel_Seats) & 1) == 0) {
            quick_play = 1;                                                /* own main phase */
        }
        if (phase_bits == 2) {                                             /* standby phase */
            if ((CALL(Card_Kind, card) & 0xffff) != KIND_CURSE_OF_FIEND) {
                phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
                goto check_quick_play;
            }
            goto activate;
        }
    check_quick_play:
        if (quick_play == 0) {
            if ((phase & 0xe) == 6) {                                      /* battle phase */
                CALL(Hint_Set, 5);
            }
            goto done;
        }
    activate:
        if ((CALL(Card_SpellIcon, card) & 0xffff) == 3) {                  /* equip spell */
            CALL(Hint_Set, 10);
        }
    try_use_set:
        if (CALL(Place_CanUseSet, side, (uint32_t)(row + 5), card & 0xffff) != 0) result = 8;
    } else {
        goto done;
    }

done:
    if (CALL(Card_IsMonster, card) == 0 && CALL(Place_HasMark, side, LINK_LASTING_MARK, KIND_COLD_WAVE) != 0) {
        result &= 0xfff7;                          /* Cold Wave: it may not be activated this turn */
    }
    return result & 0xffff;
}
