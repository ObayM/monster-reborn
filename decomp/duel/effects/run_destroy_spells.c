/* Effects that destroy spells and traps */
#include "../../types/chain.h"
#include "../../types/cursor.h"
#include "../../types/events.h"

/* Destroys the target of this effect if it is a trap; a face-down one is turned up first and covered again if it isn't */
GAME_FN(0x584160, CDECLCALL, uint16_t, Run_DestroyTrap, (uint8_t *effect)) {
    if ((FIELD(uint8_t, effect, 4) & 4) != 0)
        return 0;

    uint32_t spot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0)
        return 0;

    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;

    uint32_t kind = (uint32_t)*(uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
    if (kind == 0)
        return 0;

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0) {
        uint32_t type = CALL(Card_Type, kind);
        if ((uint16_t)type != TYPE_TRAP)
            return 0;
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, kind);
    CALL(Event_Post, player != 0 ? 0x80f1u : 0xf1u, 0xf, 0, 0);

    uint32_t type = CALL(Card_Type, kind);
    if ((uint16_t)type == TYPE_TRAP && (FIELD(uint8_t, effect, 4) & 0x10) == 0) {
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    CALL(Place_Reveal, player, place, 0);
    return 0;
}

/* Destroys the spell or trap this effect targets, turning it up first if it lies face down */
GAME_FN(0x5859e0, CDECLCALL, uint16_t, Run_DestroySpell, (Effect *effect)) {
    if ((*(uint8_t *)&effect->flags & 4) != 0)   /* the effect was negated */
        return 0;

    uint32_t spot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0)
        return 0;

    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;

    uint8_t *cards = (uint8_t *)ADDR(Place_Card);
    uint32_t kind = (uint32_t)(*(uint16_t *)(cards + offset)) & 0xfff;
    if (kind == 0)
        return 0;

    if ((cards[offset + 6] & 2) != 0) {   /* the card lies face up */
        uint32_t type = CALL(Card_Type, kind);
        if ((type & 0xffff) == TYPE_TRAP)
            return 0;
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, kind);
    CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0xf, 0, 0);
    uint32_t type = CALL(Card_Type, kind);
    if ((type & 0xffff) != TYPE_TRAP) {
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    CALL(Place_Reveal, player, place, 0);
    return 0;
}

/* Weather Report: destroys the other player's face-up Swords of Revealing Light, and if one was
 * there, puts a mark on it saying how many phases it still has to wait */
GAME_FN(0x585f50, CDECLCALL, uint32_t, Run_WeatherReport, (Effect *effect)) {
    uint32_t mask = 0;
    for (uint32_t place = PLACE_SPELL; place <= 9; place++) {
        uint32_t side = FIELD(uint8_t, effect, 2) & 1;
        Place *target = PLACE_OF(1 - side, place);
        uint8_t flags = *(uint8_t *)&target->flags;

        if (!(flags & 0x02))
            continue;
        uint32_t card = *(uint16_t *)&target->card & 0xfff;
        if ((CALL(Card_Kind, card) & 0xffff) != KIND_SWORDS_OF_REVEALING_LIGHT)
            continue;
        uint32_t shift = place + 0x10 - ((FIELD(uint8_t, effect, 2) & 1) << 4);
        mask |= 1 << (shift & 31);
    }

    uint32_t result = CALL(Field_DestroyBy, effect, mask);

    if (mask != 0) {
        uint16_t from = effect->from;
        uint8_t phase = Duel_Phase;
        uint32_t turns = (phase & 1) ^ (from & 1);

        if ((((uint8_t)from ^ phase) & 1) == 0 && (phase & 0x0e) == 0x08)
            turns = 2;
        turns &= 0x0f;

        result = CALL(Player_AddMark, from & 1, effect->id, (turns << 4) | LINK_MARK);
    }

    return result & 0xffff0000u;
}

/* destroys every spell and trap on the other side of the field */
GAME_FN(0x586850, CDECLCALL, uint16_t, Run_HarpiesFeatherDuster, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;

    /* 0x7e0 are the spell and trap places, shifted over to the other player's side */
    uint32_t shift = (0x10 - effect->player * 0x10) & 31;
    CALL(Field_DestroyBy, effect, 0x7e0 << shift);
    return 0x7f;
}

/* the scratch area of the stack frame */
typedef struct Scratch {
    uint32_t unused_00[4];
    uint32_t target;            /* 0x10  what Effect_TargetIsThere found */
    uint32_t offset;            /* 0x14  of that place in the table */
    uint32_t unused_18;
    uint32_t count;             /* 0x1c  targets done */
} Scratch;

/* of a place in the table's globals */
static uint32_t place_offset(uint32_t player, uint32_t place)
{
    return place * sizeof(Place) + player * sizeof(Player);
}

/* a byte of a place's flags, seen from its card */
#define IS_FACE_UP(offset) (GAME_VAR(uint8_t, ADDR(Place_Card) + (offset) + 6) & 2)

/* turns the face-down traps a removal card goes for face up for a moment, returns 0 */
GAME_FN(0x586b30, CDECLCALL, uint16_t, Run_FakeTrap, (uint8_t *asking, uint8_t *answered)) {
    Scratch *scratch = (Scratch *)guest_frame();
    Effect *effect = (Effect *)asking;
    Effect *cause = (Effect *)answered;
    uint8_t *cards = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));

    if ((FIELD(uint8_t, effect, 4) & 4) != 0)      /* negated */
        return 0;
    if (cause == 0)
        return 0;
    uint16_t from = effect->from;
    if (((FIELD(uint8_t, cause, 2) ^ (uint8_t)from) & 1) == 0)
        return 0;

    uint32_t offset = place_offset(from & 1u, (from >> 1) & 0x1fu);
    uint32_t card = FIELD(uint16_t, cards, offset) & 0xfffu;
    if ((uint16_t)card != effect->id)
        return 0;

    uint32_t kind = CALL(Card_Kind, cause->id) & 0xffffu;
    uint32_t target, player, place;
    if (kind > KIND_GRYPHON_WING) {
        if (kind > KIND_DRIVING_SNOW) {
            if (kind != KIND_BAIT_DOLL) return 0;
            goto one_target;
        }
        if (kind >= KIND_GUST) goto one_target;
        if (kind == KIND_FINAL_DESTINY) goto spell_row;
        if (kind == KIND_MYSTICAL_SPACE_TYPHOON) goto one_target;
        return (kind - KIND_MYSTICAL_SPACE_TYPHOON) & 0xffff0000u;
    }
    if (kind >= KIND_HEAVY_STORM) goto spell_row;
    if (kind > KIND_TIGER_DRAGON) {
        if (kind == KIND_HARPIES_FEATHER_DUSTER) goto spell_row;
        if (kind == KIND_REMOVE_TRAP) goto one_target;
        return 0;
    }
    if (kind == KIND_TIGER_DRAGON) goto both_targets;
    if (kind == KIND_TOY_MAGICIAN || kind == KIND_TRAP_MASTER) goto one_target;
    return 0;

both_targets:
    for (scratch->count = 0; scratch->count < 2; scratch->count++) {
        CALL(Effect_TargetIsThere, cause, scratch->count, &scratch->target);
        target = scratch->target;
        player = target & 0xff;
        place = (target >> 8) & 0xff;
        offset = place_offset(player & 1, place);
        scratch->offset = offset;
        card = FIELD(uint16_t, cards, offset) & 0xfffu;
        if (card != 0 && (CALL(Card_Type, card) & 0xffff) == TYPE_TRAP && !IS_FACE_UP(offset)) {
            CALL(Place_Reveal, player, place, 1);
            uint32_t shown = CALL(Event_ShowFlip, from & 1u, card);
            uint32_t number = (shown & 0xffff0000u) | ((((uint32_t)from << 15) & 0xffffu) | EVENT_WAIT);
            CALL(Event_Post, number, 0xf, 0, 0);
            CALL(Place_Reveal, player, place, 0);
        }
    }
    FIELD(uint8_t, cause, 4) |= 0x10;
    return (uint32_t)cause & 0xffff0000u;

spell_row:
    for (uint32_t row = PLACE_SPELL; row <= PLACE_FIELD; row++) {
        offset = place_offset(from & 1u, row);
        card = FIELD(uint16_t, cards, offset) & 0xfffu;
        if (card != 0 && (CALL(Card_Type, card) & 0xffff) == TYPE_TRAP && !IS_FACE_UP(offset)) {
            CALL(Place_Reveal, from & 1u, row, 1);
            CALL(Event_ShowFlip, from & 1u, card);
            CALL(Event_Post, (((uint32_t)from << 15) & 0xffffu) | EVENT_WAIT, 0xf, 0, 0);
            CALL(Place_Reveal, from & 1u, row, 0);
        }
    }
    FIELD(uint8_t, cause, 4) |= 0x10;
    return (uint32_t)cause & 0xffff0000u;

one_target:
    CALL(Effect_TargetIsThere, cause, 0, &scratch->target);
    target = scratch->target;
    player = target & 0xff;
    place = (target >> 8) & 0xff;
    offset = place_offset(player & 1, place);
    scratch->offset = offset;
    card = FIELD(uint16_t, cards, offset) & 0xfffu;
    if (card == 0)
        return 0;
    if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
        return 0;
    if ((CALL(Card_Type, card) & 0xffff) != TYPE_TRAP)
        goto mark;
    if (!IS_FACE_UP(offset)) {
        CALL(Place_Reveal, player, place, 1);
        CALL(Event_ShowFlip, from & 1u, card);
        CALL(Event_Post, (((uint32_t)from << 15) & 0xffffu) | EVENT_WAIT, 0xf, 0, 0);
        CALL(Place_Reveal, player, place, 0);
    }
    CALL(Place_DestroyBy, effect, from & 1u, (from >> 1) & 0x1fu);
mark:
    FIELD(uint8_t, cause, 4) |= 0x10;
    return (uint32_t)cause & 0xffff0000u;
}

/* destroys the effect's first target when a face-up trap lies there */
GAME_FN(0x5885a0, CDECLCALL, uint16_t, Run_RemoveTrap, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    Effect *effect_card = effect;
    uint32_t *out = (uint32_t *)&effect;   /* the looked-up value lands in the argument slot */
    int32_t found = (int32_t)CALL(Effect_TargetIsThere, effect_card, 0, out);
    if (found == 0) {
        return 0;
    }

    uint32_t target = *out;
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0) {
        return 0;
    }
    if ((CALL(Card_Type, spot->card.id) & 0xffff) != TYPE_TRAP) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }

    CALL(Place_DestroyBy, effect_card, player, place);
    return 0;
}

GAME_FN(0x589830, CDECLCALL, uint32_t, Run_HeavyStorm, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;
    return (CALL(Field_DestroyBy, effect, 0x7e007e0) & 0xffff0000u) | 0x7fu;
}

/* Dust Tornado: destroys a Spell or Trap card on the table; a card from the hand may be set with it */
GAME_FN(0x58a2c0, CDECLCALL, uint16_t, Run_DustTornado, (Effect *effect)) {
    if (effect->negated)
        return 0;
    switch (CHAIN_STATE.run_step) {
    case 0x7d:
        CALL(Hand_ActivateSpell, (uint32_t)(FIELD(uint8_t, effect, 2) & 1),
                   (uint32_t)Question_Result, 0);
        break;
    case 0x7e:
        if (Dialog_Answer != 0) {
            CALL(Question_HandCard, (uint32_t)(FIELD(uint8_t, effect, 2) & 1),
                       effect->id);
            return 0x7d;
        }
        break;
    case 0x7f:
        if (((const uint8_t *)ADDR(Player_HandCount))[(FIELD(uint8_t, effect, 2) & 1) * 0xd44] != 0 &&
            (int32_t)CALL(Field_FindFreeSpellZone, (uint32_t)(FIELD(uint8_t, effect, 2) & 1)) != -1) {
            uint32_t player = FIELD(uint8_t, effect, 2) & 1;
            if (((const uint8_t *)ADDR(Player_HandCount))[player * 0xd44] != 0) {
                int32_t hand_index = 0;
                uint32_t entry = player;
                for (;;) {
                    entry = ((const uint32_t *)ADDR(Player_Hand))[hand_index + entry * 0x351];
                    int32_t result = (int32_t)CALL(Card_IsMonster, entry & 0xfff);
                    if (result == 0) {
                        result = (int32_t)CALL(Card_IsUnplayable, entry & 0xfff);
                        if (result == 0)
                            break;
                    }
                    hand_index = hand_index + 1;
                    entry = FIELD(uint8_t, effect, 2) & 1;
                    if ((int32_t)(uint32_t)((const uint8_t *)ADDR(Player_HandCount))[entry * 0xd44] <= hand_index)
                        return 0;
                }
                if ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >>
                     (FIELD(uint8_t, effect, 2) & 1) & 1) == 0) {
                    CALL(Dialog_SetText, STR(0x2d, "Do you wish to set Spell/Trap cards on the Field?"));
                    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                    return 0x7e;
                }
                Dialog_Answer = 0;
                return 0x7e;
            }
        }
        break;
    case 0x80: {
        uint32_t spot = (uint32_t)effect;
        if ((int32_t)CALL(Effect_TargetIsThere, (uint32_t)effect, 0, (uint32_t)&spot) != 0) {
            CALL(Place_DestroyBy, (uint32_t)effect, spot & 0xff, (spot >> 8) & 0xff);
        }
        return 0x7f;
    }
    }
    return 0;
}

GAME_FN(0x5912f0, CDECLCALL, uint16_t, Run_BaitDoll, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) {
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place_no = (target >> 8) & 0xff;
    uint32_t target_offset = 0x90u * target_place_no + 0xd44u * (target_player & 1);
    *(uint32_t *)((uint8_t *)guest_frame() + 0xc) = target_offset;

    Place *target_place = PLACE_OF(target_player, target_place_no);
    uint32_t card = target_place->card.id;
    if (card != 0 && !target_place->face_up) {
        CALL(Place_TurnOverBy, effect, target_player, target_place_no, 0);
        CALL(Event_ShowFlip, target_player, card);

        uint32_t ev1 = EVENT_OF(effect->player, EVENT_WAIT);
        CALL(Event_Post, ev1, 15, 0, 0);

        uint32_t card_type = (uint16_t)CALL(Card_Type, card);
        if (card_type == TYPE_TRAP && (effect->flags & 0x10) == 0) {
            uint32_t card16 = card & 0xffff;
            *(uint32_t *)((uint8_t *)guest_frame() + 4) = card16;
            if (CALL(Place_CanUseSet, target_player, target_place_no, card16) == 0) {
                CALL(Place_DestroyBy, effect, target_player, target_place_no);
            } else {
                CALL(Event_ShowEffect, target_player, card, target_place_no);
                uint32_t card_word = target_place->card.word;
                uint32_t serial = Card_Serial(card_word);
                uint32_t queue_args = (((target_place_no & 0x1f) | (target_player << 15)) << 16) | card16;
                CALL(Effect_QueueAlways, queue_args, serial);
            }
        } else {
            CALL(Place_TurnOverBy, effect, target_player, target_place_no, 0);
        }
    }

    uint16_t from = effect->from;
    uint32_t from_player = from & 1;
    uint32_t from_place_no = (from >> 1) & 0x1f;
    Place *from_place = PLACE_OF(from_player, from_place_no);
    Card from_card = from_place->card;
    if (from_card.id != 0) {
        CALL(Place_ReturnToDeckBy, effect, from_player, from_place_no);
        uint32_t ev2 = EVENT_OF(from_card.owner, EVENT_SHUFFLE_DECK);
        CALL(Event_Post, ev2, 1, 0, 0);
    }
    return 0;
}
