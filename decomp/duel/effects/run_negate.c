/* Effects on other effects: negating, redirecting, forbidding */
#include "../../types/events.h"

/* The Reverse Trap card: it sets DUEL_FLAG_REVERSED unless the effect was negated. */
GAME_FN(0x586b10, CDECLCALL, uint32_t, Run_ReverseTrap, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000;
    return CALL(Duel_ChangeFlag, DUEL_FLAG_REVERSED, 1) & 0xffff0000;
}

/* of a place in the table's globals */
#define PLACE_OFFSET(player, place) ((place) * sizeof(Place) + (player) * sizeof(Player))
#define CARD_AT(player, place) (GAME_VAR(uint32_t, ADDR(Place_Card) + PLACE_OFFSET(player, place)) & 0xfff)

/* negates what already lies there: traps, spells or lasting cards */
GAME_FN(0x5872b0, CDECLCALL, uint16_t, Run_NegateOnTable, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint16_t id = effect->id;
    uint16_t from = effect->from;

    uint32_t stale = ORIG_STACK(uint32_t, 0x00);
    /* the card's id also goes into the saved edi slot on the stack */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = (stale & 0xffff0000u) | id;

    uint32_t player = from & 1u;
    uint32_t place = (from >> 1) & 0x1fu;
    if (CARD_AT(player, place) != id)
        return 0;

    switch (Ask_RunStep) {
    case 0x80:
        Ask_RunCount = 0;
        return 0x7f;

    case 0x7f:
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 5;      /* the first spell and trap place */
        return 0x7e;

    case 0x7e: {    /* one place, on the other side first */
        uint32_t side = player;
        if (Ask_RunCount == 0)
            side = 1 - player;

        uint32_t row = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint32_t card = CARD_AT(side & 1, row);
        if (card != 0 && (side != player || row != place)) {
            if (GAME_VAR(uint8_t, ADDR(Place_Flags) + PLACE_OFFSET(side & 1, row)) & 2) {    /* face up */
                uint32_t matches = 0;
                uint16_t kind = (uint16_t)CALL(Card_Kind, id);

                if (kind <= KIND_IMPERIAL_ORDER) {
                    if (kind == KIND_IMPERIAL_ORDER) {
                        uint16_t type = (uint16_t)CALL(Card_Type, card);
                        matches = type != TYPE_TRAP;
                    } else if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                        uint16_t type = (uint16_t)CALL(Card_Type, card);
                        matches = type == TYPE_TRAP;
                    }
                } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
                    matches = CALL(Card_IsLasting, side, row, card);
                }

                /* the card may have changed while asking */
                uint16_t kind_now = (uint16_t)CALL(Card_Kind, CARD_AT(side & 1, row));
                if (kind_now != KIND_SPIRITUALISM && matches != 0)
                    CALL(Event_Post, (side << 15) | EVENT_NEGATE_PLACE, row, 1, 0);
            }
        }
        return 0x7d;
    }

    case 0x7d: {    /* the next place, then the other side */
        uint8_t next = GAME_VAR(uint8_t, ADDR(Ask_CostStep)) + 1;
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = next;
        if (next <= PLACE_FIELD)
            return 0x7e;

        uint16_t count = Ask_RunCount * 0x100u + 0x100u;
        Ask_RunCount = count >> 8;
        return 0x78 + (count < 0x200u ? 7 : 0);
    }

    case 0x78: {    /* from now on as well */
        uint16_t kind = (uint16_t)CALL(Card_Kind, id);

        if (kind <= KIND_IMPERIAL_ORDER) {
            if (kind == KIND_IMPERIAL_ORDER) {
                CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_SPELLS, 1, 0, 0);
                return 0;
            }
            if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_TRAPS, 1, 0, 0);
                return 0;
            }
        } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
            CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_EQUIPS, 1, 0, 0);
        }
        return 0;
    }

    default:
        return 0;
    }
}

/* The counter traps: each kind negates the effect it answers in its own way. */
GAME_FN(0x588d90, CDECLCALL, uint32_t, Run_NegateAndDestroy, (Effect *effect, Effect *cause))
{
    uint32_t result;
    uint32_t kind;
    uint32_t mask;
    uint32_t cause_kind;
    uint32_t from;
    uint32_t player;
    uint32_t place;
    uint32_t card_word;
    uint32_t scratch;

    if (effect->negated) return 0;
    if (cause == 0) return 0;
    if (Ask_RunStep != 0x80) return 0;

    result = CALL(Card_Kind, effect->id);
    kind = result & 0xffffu;

    if (kind > KIND_GRYPHON_WING) {
        if (kind == KIND_BREAKER_THE_MAGICAL_WARRIOR || kind == KIND_RIRYOKU_FIELD) {
            goto negate_place;
        }
        if (kind != KIND_HARPIE_LADY_2) {
            return (kind - KIND_RIRYOKU_FIELD) & 0xffff0000u;
        }
        /* Harpie Lady 2 only answers a flip effect if her own card is still in that place */
        from = effect->from;
        player = from & 1u;
        place = (from >> 1) & 0x1fu;
        card_word = *(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + place * 0x90u + player * 0xd44u);
        if ((card_word & 0xfffu) != (uint32_t)effect->id) return 0;
        result = CALL(Card_HasFlipEffect, cause->id, -1);
        if (result == 0) return 0;
        *(uint8_t *)&cause->flags |= 0x0eu;
        return result & 0xffff0000u;
    }

    if (kind == KIND_GRYPHON_WING) {
        result = CALL(Card_Kind, cause->id);
        if ((result & 0xffffu) != KIND_HARPIES_FEATHER_DUSTER) return result & 0xffff0000u;
        if (((cause->from ^ effect->from) & 1u) == 0) return result & 0xffff0000u;
        cause->flags |= 4;
        mask = 0x7e0u << ((0x10u - (((uint32_t)effect->from & 1u) << 4)) & 31u);
        result = CALL(Field_DestroyBy, effect, mask);
        return result & 0xffff0000u;
    }

    scratch = kind - KIND_WHITE_HOLE;
    if (scratch > 0xbu) return scratch & 0xffff0000u;

    if (kind == KIND_WHITE_HOLE) {
        cause_kind = CALL(Card_Kind, cause->id);
        if ((cause_kind & 0xffffu) != KIND_DARK_HOLE) return cause_kind & 0xffff0000u;
        if (((cause->from ^ effect->from) & 1u) == 0) return cause_kind & 0xffff0000u;
        cause->flags |= 4;
        mask = 0x1fu << ((0x10u - (((uint32_t)effect->from & 1u) << 4)) & 31u);
        result = CALL(Field_DestroyBy, effect, mask);
        return result & 0xffff0000u;
    }

    if (kind == KIND_CALL_OF_THE_GRAVE) {
        cause_kind = CALL(Card_Kind, cause->id);
        if ((cause_kind & 0xffffu) != KIND_MONSTER_REBORN) return cause_kind & 0xffff0000u;
        from = cause->from;
        if (((from ^ effect->from) & 1u) == 0) return cause_kind & 0xffff0000u;
        cause->flags |= 4;
        scratch = (cause_kind & 0xffff0000u) | from;
        scratch = (scratch << 15) | EVENT_NEGATE_PLACE;
        result = CALL(Event_Post, scratch, (from >> 1) & 0x1fu, 1u, 0u);
        return result & 0xffff0000u;
    }

    if (kind == KIND_ANTI_RAIGEKI) {
        cause_kind = CALL(Card_Kind, cause->id);
        if ((cause_kind & 0xffffu) != KIND_RAIGEKI) return cause_kind & 0xffff0000u;
        if (((cause->from ^ effect->from) & 1u) == 0) return cause_kind & 0xffff0000u;
        cause->flags |= 4;
        from = effect->from;
        player = from & 1u;
        mask = (1u << ((((from >> 1) & 0x1fu) + (player << 4)) & 31u))
             | (0x1fu << ((0x10u - (player << 4)) & 31u));
        result = CALL(Field_DestroyBy, effect, mask);
        return result & 0xffff0000u;
    }

    if (kind == KIND_MAGIC_JAMMER || kind == KIND_SEVEN_TOOLS_OF_THE_BANDIT) {
        goto negate_place;
    }
    return 0;

negate_place:
    from = cause->from;
    CALL(Event_Post, (from << 15) | EVENT_NEGATE_PLACE, (from >> 1) & 0x1fu, 1u, 0u);
    *(uint8_t *)&cause->flags |= 0x0eu;
    result = CALL(Place_DestroyNegated, effect, from & 1u, (from >> 1) & 0x1fu);
    return result & 0xffff0000u;
}

/* Fairy's Hand Mirror: give the spell it answers the monster that was picked as the new target */
GAME_FN(0x589c00, CDECLCALL, uint16_t, Run_FairysHandMirror, (Effect *effect, Effect *cause)) {
    Effect *mirror = effect;
    uint32_t spot;

    if (mirror->negated)
        return 0;
    /* Effect_TargetIsThere puts the place of target 0 over the first argument on the stack */
    if (CALL(Effect_TargetIsThere, mirror, 0, &effect) == 0)
        return 0;
    spot = (uint32_t)effect;
    if (PLACE_OF(spot & 1, (spot >> 8) & 0xff)->card.id == 0)
        return 0;
    cause->targets[0] = mirror->targets[0];
    return 0;
}

/* the card being played, who uses it, and a flag that makes the whole check idle */
typedef struct {
    uint16_t id;        /* 0x00 */
    uint16_t player;    /* 0x02 */
    uint8_t flags;      /* 0x04 */
} CardCheckArg;
_Static_assert(offsetof(CardCheckArg, id) == 0 &&
               offsetof(CardCheckArg, player) == 2 &&
               offsetof(CardCheckArg, flags) == 4, "CardCheckArg");

/* equips, field spells, lasting spells or lasting traps */
GAME_FN(0x58b5e0, CDECLCALL, uint16_t, Run_NegateByIcon, (CardCheckArg *param)) {
    if (param->flags & 4) return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t t = (CALL(Card_Kind, param->id) & 0xffff) - KIND_ARMORED_GLASS;
        if (t <= 3) {
            uint32_t number;
            switch (t) {
            case 0: number = EVENT_NO_EQUIPS_TODAY; break;
            case 1: number = EVENT_NO_FIELD_SPELLS_TODAY; break;
            case 2: number = EVENT_NO_LASTING_SPELLS_TODAY; break;
            default: number = EVENT_NO_LASTING_TRAPS_TODAY; break;
            }
            CALL(Event_Post, EVENT_OF(param->player & 1, number), 1u, 0u, 0u);
        }
        return 0;
    }
    if (step != 0x80) return 0;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = i == 0 ? 1 - (param->player & 1) : param->player & 1;
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            uint32_t card_id = spot->card.id;
            if (card_id == 0 || !spot->face_up) continue;

            uint32_t t = (CALL(Card_Kind, param->id) & 0xffff) - KIND_ARMORED_GLASS;
            if (t > 3) continue;

            int match = 0;
            switch (t) {
            case 0:     /* equips, and monsters of any kind */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 3 ||
                        (uint16_t)CALL(Card_Type, card_id) < TYPE_TRAP;
                break;
            case 1:     /* field spells */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 2 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_SPELL;
                break;
            case 2:     /* lasting spells */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 4 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_SPELL;
                break;
            default:    /* lasting traps */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 4 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_TRAP;
                break;
            }
            if (match) CALL(Event_Post, EVENT_OF(player, EVENT_NEGATE_PLACE), place, 1u, 0u);
        }
    }
    return 0x7f;
}

/* the card Prohibition names may not be used while Prohibition lies on the table */
GAME_FN(0x58c430, CDECLCALL, uint16_t, Run_Prohibition, (Effect *effect)) {
    if (!effect->negated && PLACE_OF(effect->player, effect->place)->card.id == effect->id)
        CALL(Field_RunProhibition, effect->player, effect->place);
    return 0;
}

/* Solemn Judgment: negates the spell or trap it is used against, or the summon it answers */
GAME_FN(0x58d480, CDECLCALL, uint16_t, Run_SolemnJudgment, (Effect *effect, Effect *cause)) {
    if (effect->negated)
        return 0;

    if (cause) {
        uint32_t type = CALL(Card_Type, cause->id) & 0xffff;
        if (type >= TYPE_TRAP && type <= TYPE_SPELL) {
            uint32_t from = cause->from;
            CALL(Event_Post, (from << 15) | EVENT_NEGATE_PLACE, (from >> 1) & 0x1f, 1, 0);
            FIELD(uint8_t, cause, 4) |= 0x0e;   /* destroyed, negated, to the graveyard */
            return CALL(Place_DestroyNegated, effect, cause->player, cause->place) & 0xffff0000;
        }
    }

    if (effect->index >= 0x20 && effect->index <= 0x22) {
        uint32_t target = (uint16_t)effect->value;
        uint32_t player = (target >> 8) & 1;
        uint32_t place = (target >> 9) & 0xf;

        if (PLACE_OF(player, place)->card.id != 0) {
            CALL(Event_Post, ((target & 0xff01) << 7) | EVENT_NEGATE_PLACE, place, 1, 0);
            target = (uint16_t)effect->value;
            player = (target >> 8) & 1;
            place = (target >> 9) & 0xf;
            return CALL(Place_DestroyNegated, effect, player, place) & 0xffff0000;
        }
    }

    return 0;
}

/* Negates the effect it answers and destroys its card */
GAME_FN(0x58d590, CDECLCALL, uint16_t, Run_HornOfHeaven, (Effect *effect)) {
    if (!effect->negated) {
        uint32_t target = effect->value;
        CALL(Event_Post, ((target & 0xff01) << 7) | EVENT_NEGATE_PLACE, (target >> 9) & 0xf, 1, 0);
        target = effect->value;
        CALL(Place_DestroyNegated, effect, (target >> 8) & 1, (target >> 9) & 0xf);
    }
    return 0;
}

/* Mystical Refpanel: answers the effect that was used against it */
GAME_FN(0x58e830, CDECLCALL, uint32_t, Run_MysticalRefpanel, (Effect *effect, Effect *cause))
{
    Effect *answered = effect;
    if (!effect->negated) {
        answered = cause;
        cause->targets[0] = cause->targets[0] == 0;
    }
    return (uint32_t)answered & 0xffff0000u;
}

/* ColdWave: each player gets a mark that counts the turns until the spell wears off */
GAME_FN(0x58ee90, CDECLCALL, uint16_t, Run_ColdWave, (Effect *effect)) {
    uint32_t result;

    if (effect->negated)
        return 0;

    result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        /* the high half of from is whatever the call before returned */
        uint32_t from = (result & 0xffff0000u) | effect->id;
        uint8_t count = (GAME_VAR(uint8_t, ADDR(Duel_Turn)) + 2) * 2 + effect->player;

        result = CALL(Player_AddMark, player, from, (uint32_t)count << 8 | 0x0d);
    }
    return result & 0xffff0000u;
}

/* turns a spell or an attack on another monster, whichever it was used against */
GAME_FN(0x58f140, CDECLCALL, uint16_t, Run_Shift, (Effect *effect, uint32_t link)) {
    if (effect->negated)
        return 0;

    switch (effect->targets[1]) {
    case LINK_EQUIP:
        return CALL(Run_FairysHandMirror, effect, link);
    case LINK_TARGET:
        /* an attack has been declared, and the damage isn't being worked out yet */
        return (GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 3) == 2 ? CALL(Run_RedirectAttack, effect, link) : 0;
    }
    return 0;
}

/* Magic Drain: the other player may discard a spell card to stop it */
GAME_FN(0x58f4b0, CDECLCALL, uint32_t, Run_MagicDrain, (Effect *effect, Effect *cause))
{
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x7e) {
        if (!cause)
            return 0;
        uint32_t type = CALL(Card_Type, cause->id);
        if ((type & 0xffff) != TYPE_SPELL)
            return type & 0xffff0000;
        uint16_t from = cause->from;
        FIELD(uint8_t, cause, 4) |= 0x0e;   /* destroyed, negated, to_grave */
        CALL(Event_Post, ((type & 0xffff0000) | from) << 15 | EVENT_NEGATE_PLACE, (from >> 1) & 0x1f, 1, 0);
        return CALL(Place_DestroyNegated, effect, cause->from & 1, (cause->from >> 1) & 0x1f) & 0xffff0000;
    }
    if (step == 0x7f) {
        if (Question_Result == 0)
            return 0x7e;
        return CALL(Question_DiscardCost, 1 - effect->player, 1, 0, 1) & 0xffff0000;
    }
    if (step == 0x80) {
        uint32_t active = CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
        if (active != 0)
            return (active & 0xffff0000) | 0x7e;
        if (CALL(Hand_HasEnough, 1 - effect->player, 1, 0, 0, 1) == 0)
            return 0x7e;
        return (CALL(Question_YesNo, 1 - effect->player, KIND_MAGIC_DRAIN) & 0xffff0000) | 0x7f;
    }
    return (step - 0x80) & 0xffff0000;
}

/* Mask of Dispel: only goes off on the spell it lies on, and then ties itself to that spell's target */
GAME_FN(0x58ff70, CDECLCALL, uint16_t, Run_MaskOfDispel, (Effect *effect))
{
    uint16_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = from >> 1 & 0x1f;
    if (PLACE_OF(player, place)->card.id != effect->id)
        return 0;
    if (!CALL(Effect_TargetIsThere, effect, 0, 0))
        return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    if (!CALL(Target_MaskOfDispel, effect, target & 0xffff))
        return 0;
    from = effect->from;
    CALL(Event_AddLink, from & 1, TABLE_SPOT(from & 1, from >> 1 & 0x1f), target, LINK_TARGET);
    return 0;
}
