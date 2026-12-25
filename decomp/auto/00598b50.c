#include "../types/duel.h"

/* continuous and equip cards, they only work while they're out */
GAME_FN(0x598b50, CDECLCALL, uint32_t, Card_IsLasting, (uint32_t player, int32_t place, int32_t kind)) {
    if (kind == 0) return 0;
    if (place >= 5 && place < 10 && CALL(Card_IsMonster, kind) != 0) return 1;
    if ((CALL(Card_SpellIcon, kind) & 0xffff) == 3) {
        if (place <= 4) return 0;
        if (place > 10) return 1;
        return PLACE_OF(player, place)->face_up;
    }
    uint16_t id = (uint16_t)CALL(Card_Kind, kind);
    if (id == KIND_KUNAI_WITH_CHAIN || id == KIND_METALMORPH || id == KIND_THE_MASK_OF_REMNANTS) {
        if (place >= 5 && place < 10) {
            Place *spot = PLACE_OF(player, place);
            if (spot->face_up && !spot->in_use) return 1;
        }
    }
    return 0;
}
