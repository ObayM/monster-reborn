#include "../types/events.h"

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
