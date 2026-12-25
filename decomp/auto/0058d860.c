#include "../types/duel.h"

GAME_FN(0x58d860, CDECLCALL, uint32_t, Run_MirrorWall, (Effect *effect)) {
    uint32_t side = effect->value & 0xff;
    uint32_t idx = (effect->value >> 8) & 0xff;
    uint32_t ret = 0;

    *(uint32_t *)((uint8_t *)guest_frame() + 0x10) = side;

    if (!effect->negated) {
        uint32_t card_player = effect->player;
        uint32_t card_place = effect->place;
        Place *place = PLACE_OF(card_player, card_place);
        if (place->card.id == effect->id && side != card_player && effect->index == 0x12) {
            int32_t link = CALL(Place_FindLink, side, idx, card_player, card_place);
            if (link >= 0) {
                ret = (uint32_t)link;
            } else {
                uint32_t place_spot = TABLE_SPOT(side, idx);
                uint32_t from_spot = TABLE_SPOT(card_player, card_place);
                ret = CALL(Event_AddLink, card_player, from_spot, place_spot, LINK_WHILE_OUT);
            }
        }
    }
    return ret & 0xffff0000u;
}
