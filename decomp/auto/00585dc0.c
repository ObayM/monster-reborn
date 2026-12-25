#include "../types/duel.h"

/* drops the card's lasting mark and links the other player's Cyber Dinosaur to it */
GAME_FN(0x585dc0, CDECLCALL, uint32_t, Run_SkullArchfiendOfLightning, (Effect *effect)) {
    uint32_t id = effect->id;
    uint32_t player = effect->player;
    uint32_t place = effect->place;

    uint32_t kind = CALL(Card_Kind, id, 1) & 0xffff;
    CALL(Place_PostMarkDrop, player, place, kind, 1);

    player = effect->player;
    place = effect->place;
    uint32_t here = TABLE_SPOT(player, place);
    uint32_t dinosaur = (1 - player) << 8 | KIND_CYBER_DINOSAUR;

    uint32_t card = CALL(Card_FromKind, KIND_SKULL_ARCHFIEND_OF_LIGHTNING, here, dinosaur);
    uint32_t link = CALL(Event_AddLink, effect->player, card, here, dinosaur);
    return link & 0xffff0000u;
}
