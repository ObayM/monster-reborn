#include "../types/duel.h"

/* The Legendary Fisherman and Aquabizarre under Umi */
GAME_FN(0x56c460, CDECLCALL, uint32_t, Monster_IgnoresSpells, (uint32_t side, int32_t idx)) {
    Place *place = PLACE_OF(side, idx);
    uint32_t card = place->card.id;
    if (card == 0)
        return 0;
    uint32_t id = CALL(Card_Kind, card) & 0xffff;
    if (id != KIND_THE_LEGENDARY_FISHERMAN && id != KIND_DIVINE_DRAGON_AQUABIZARRE)
        return 0;
    if (!CALL(Terrain_Is, KIND_UMI))
        return 0;
    if (idx >= 5)
        return 0;
    if (!place->face_up)
        return 0;
    if (CALL(Card_IsProhibited, card, Card_Serial(place->card.word)))
        return 0;
    return 1;
}
