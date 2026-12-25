#include "../types/duel.h"

/* Multiply: a face-up Kuriboh or Arcana Force XIV to give as tribute */
GAME_FN(0x57b730, CDECLCALL, uint32_t, Target_Multiply, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (CALL(Place_CanTribute, effect->player, player, place) == 0)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (!target->face_up)
        return 0;

    uint32_t kind = CALL(Card_Kind, target->card.id) & 0xffff;
    return kind == KIND_KURIBOH || kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE;
}
