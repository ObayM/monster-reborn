#include "../types/duel.h"

/* Only acts while its card is still in the place the effect names, then posts an event and adds a link */
GAME_FN(0x586290, CDECLCALL, uint32_t, Run_FangOfCritias, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t place = effect->place;
    if (PLACE_OF(player, place)->card.id != effect->id)
        return 0;
    CALL(Event_Post, (effect->from << 15) | 0x94, place, 0, 0);
    uint8_t turn = GAME_VAR(uint8_t, ADDR(Duel_Turn));
    uint32_t spot = TABLE_SPOT(player, place);
    uint32_t link = LINK_LASTING_MARK | (uint32_t)(uint8_t)(turn << 1) << 8;
    return CALL(Event_AddLink, player, effect->id, spot, link) & 0xffff0000u;
}
