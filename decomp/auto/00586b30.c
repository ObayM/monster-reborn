#include "../types/events.h"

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
