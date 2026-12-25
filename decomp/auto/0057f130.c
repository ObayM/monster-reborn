#include "../types/duel.h"

/* that many cards besides one, to discard */
GAME_FN(0x57f130, CDECLCALL, uint32_t, Hand_HasEnough,
        (uint32_t player, int32_t remaining, uint32_t target, uint32_t monsters_only, uint32_t spells_only))
{
    Player *hand_owner = PLAYER_OF(player);
    /* while Anti Spell Fragrance is active, spells can't be discarded */
    uint32_t spells_locked = (int32_t)CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) > 0;

    for (uint32_t i = 0; i < hand_owner->hand_count; i++) {
        Card *card = &hand_owner->hand[i];
        uint32_t kind = card->id;
        uint32_t counts = kind > 0;

        if (kind == target) {
            counts = 0;
            target = 0;
        }
        if (monsters_only != 0 && CALL(Card_IsMonster, kind) == 0) counts = 0;
        if (spells_only != 0 && (uint16_t)CALL(Card_Type, kind) != TYPE_SPELL) counts = 0;
        if (spells_locked != 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL) counts = 0;
        if (CALL(Hand_IsParasite, player, &card->word) == 0 && counts != 0) remaining--;
    }
    return remaining <= 0;
}
