#include "../types/duel.h"

/* on the table (0x4000) or in the hand (0x8000), a substitute if need be */
GAME_FN(0x591a10, CDECLCALL, uint32_t, Fusion_FindMaterial,
        (uint32_t player, uint32_t kind, uint32_t exclude_a, uint32_t exclude_b)) {
    uint16_t wanted = (uint16_t)kind;
    uint16_t skip_a = (uint16_t)exclude_a;
    uint16_t skip_b = (uint16_t)exclude_b;
    Player *owner = PLAYER_OF(player);

    for (uint32_t i = 0; i < 5; i++) {
        Place *place = PLACE_OF(player, i);
        uint32_t id = place->card.id;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, player, i) != 0) continue;
        uint32_t code = Card_Serial(place->card.word);
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if ((CALL(Card_Kind, id) & 0xffff) != wanted &&
            (CALL(Card_Kind, id) & 0xffff) != (uint32_t)(wanted + 2000)) continue;
        uint32_t result = i + 0x4000;
        if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
    }

    for (uint32_t i = 0; i < owner->hand_count; i++) {
        Card entry = owner->hand[i];
        uint32_t id = entry.id;
        if (id != 0) {
            uint32_t code = Card_Serial(entry.word);
            if (CALL(Card_IsProhibited, id, code) == 0) {
                if ((CALL(Card_Kind, id) & 0xffff) == wanted ||
                    (CALL(Card_Kind, id) & 0xffff) == (uint32_t)(wanted + 2000)) {
                    uint32_t result = i + 0x8000;
                    if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
                }
            }
        }
    }

    for (uint32_t i = 0; i < 5; i++) {
        Place *place = PLACE_OF(player, i);
        uint32_t id = place->card.id;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, player, i) != 0) continue;
        uint32_t code = Card_Serial(place->card.word);
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if (CALL(Card_IsFusionSubstitute, id) == 0) continue;
        uint32_t result = i + 0x4000;
        if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
    }

    for (uint32_t i = 0; i < owner->hand_count; i++) {
        Card entry = owner->hand[i];
        uint32_t id = entry.id;
        if (id != 0) {
            uint32_t code = Card_Serial(entry.word);
            if (CALL(Card_IsProhibited, id, code) == 0) {
                if (CALL(Card_IsFusionSubstitute, id) != 0) {
                    uint32_t result = i + 0x8000;
                    if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
                }
            }
        }
    }

    return 0xffff;
}
