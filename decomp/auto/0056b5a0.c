#include "../types/duel.h"

/* whether the monster may still change its position */
GAME_FN(0x56b5a0, CDECLCALL, uint32_t, Monster_CanChangePosition, (uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0) {
        return 0;
    }
    if (spot->position_locked) {
        if (player != SEATS.viewer) {
            return 0;
        }
        CALL(Hint_Set, 3);
        return 0;
    }
    if (CALL(Player_HasMark, player, KIND_MESMERIC_CONTROL) != 0 ||
        CALL(Place_CountAttached, player, place, KIND_SPELLBINDING_CIRCLE) != 0 ||
        CALL(Place_CountAttached, player, place, KIND_SHADOW_SPELL) != 0) {
        goto fail;
    }

    uint32_t kind = CALL(Card_Kind, spot->card.id);
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT) -
            (int32_t)((kind & 0xffff) == KIND_THOUSAND_EYES_RESTRICT);
    if (count > 0 ||
        CALL(Place_HasMark, player, place, KIND_GOBLIN_ELITE_ATTACK_FORCE) != 0 ||
        ((int32_t)CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR) > 0 && spot->face_up &&
         (CALL(Monster_Race, player, place) & 0xffff) == 1)) {
        goto fail;
    }

    if (CALL(Card_IsProhibited, spot->card.id, Card_Serial(spot->card.word)) == 0) {
        return 1;
    }
    if (player != SEATS.viewer) {
        return 0;
    }
    CALL(Hint_Set, 0x10);
    return 0;

fail:
    if (player == SEATS.viewer) {
        CALL(Hint_Set, 0x12);
    }
    return 0;
}
