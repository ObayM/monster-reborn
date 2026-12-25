#include "../types/duel.h"

/* whether the monster may still change its position */
GAME_FN(0x56b5a0, CDECLCALL, uint32_t, Monster_CanChangePosition, (uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    uint32_t offset = place * 0x90 + side * 0xd44;
    uint32_t card_word;
    uint32_t kind;
    int32_t count;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) == 0) {
        return 0;
    }
    if (GAME_VAR(uint32_t, ADDR(Place_State) + offset) & 0x20000) {
        if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            return 0;
        }
        CALL(Hint_Set, 3);
        return 0;
    }
    if (CALL(Player_HasMark, player, KIND_MESMERIC_CONTROL) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_SPELLBINDING_CIRCLE) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_SHADOW_SPELL) != 0) goto fail;

    kind = CALL(Card_Kind, GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff);
    count = (int32_t)CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT) -
            (int32_t)((kind & 0xffff) == KIND_THOUSAND_EYES_RESTRICT);
    if (count > 0) goto fail;
    if (CALL(Place_HasMark, player, place, KIND_GOBLIN_ELITE_ATTACK_FORCE) != 0) goto fail;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR) > 0 &&
        (GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 2) != 0 &&
        (CALL(Monster_Race, player, place) & 0xffff) == 1) {
        goto fail;
    }

    card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
    if (CALL(Card_IsProhibited, card_word & 0xfff, ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) == 0) {
        return 1;
    }
    if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        return 0;
    }
    CALL(Hint_Set, 0x10);
    return 0;

fail:
    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        CALL(Hint_Set, 0x12);
    }
    return 0;
}
