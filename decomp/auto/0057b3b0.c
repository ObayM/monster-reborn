#include "../types/duel.h"

/* Tailor of the Fickle: another monster the equip card fits on */
GAME_FN(0x57b3b0, CDECLCALL, uint32_t, Target_TailorOfTheFickle, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;
    uint32_t player = spot & 0xff;

    if (place < 5 || place > 10) return 0;

    Place *slot = PLACE_OF(player, place);
    uint32_t id = slot->card.id;
    if (id == 0) return 0;
    if (CALL(Card_IsLasting, player, place, id) == 0) return 0;

    uint32_t attached = CALL(Place_AttachedTo, player, place);

    if (slot->in_use && (uint16_t)attached == 0xffff) {
        uint32_t count = 0;
        for (uint32_t target_player = 0; target_player < 2; target_player++) {
            for (uint32_t target_place = 0; target_place < 5; target_place++) {
                if (CALL(Place_EquipFits, player, place, target_player, target_place) != 0)
                    count++;
            }
        }
        return count > 1;
    }

    for (uint32_t target_player = 0; target_player < 2; target_player++) {
        for (uint32_t target_place = 0; target_place < 5; target_place++) {
            if ((uint16_t)attached != (uint16_t)(target_place << 8 | target_player)
                    && CALL(Place_EquipFits, player, place, target_player, target_place) != 0)
                return 1;
        }
    }
    return 0;
}
