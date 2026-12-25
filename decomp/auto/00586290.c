#include "../cards.h"

/* Only acts while its card is still in the place the effect names, then posts an event and adds a link */
GAME_FN(0x586290, CDECLCALL, uint32_t, Run_FangOfCritias, (Effect *effect)) {
    uint32_t from = effect->from;               /* player in bit 0, place in bits 1 to 5 */
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;

    if (PLACE_OF(player, place)->card.id != effect->id)
        return 0;

    CALL(Event_Post, (from << 15) | 0x94, place, 0, 0);

    uint32_t turn = GAME_VAR(uint8_t, ADDR(Duel_Turn));
    uint32_t self_spot = (place << 8) | player;
    uint32_t link_value = ((uint32_t)(uint8_t)(turn << 1) << 8) | 0xb;
    return CALL(Event_AddLink, player, effect->id, self_spot, link_value) & 0xffff0000u;
}
