#include "../types/duel.h"

/* the kind of the link another table card has to this one, 0 in an empty place and 0xffff0000 if there is none */
GAME_FN(0x56fbc0, CDECLCALL, uint32_t, Place_KindOfOwnLink, (uint32_t player, uint32_t place)) {
    uint32_t from_player;
    uint32_t from_place;
    uint32_t last = 0;
    uint32_t owner = player & 1u;
    uint32_t offset = place * 0x90u + owner * 0xd44u;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0x0fffu) == 0u)
        return 0u;

    for (from_player = 0u; from_player < 2u; ++from_player) {
        for (from_place = 0u; from_place <= PLACE_FIELD; ++from_place) {
            uint32_t link = CALL(Place_FindLink, from_player, from_place, player, place);
            if ((int32_t)link >= 0) {
                /* twice this index is the kind byte's offset from Place_LinkKind */
                uint32_t slot = link + from_place * 0x48u;
                uint32_t at = slot + (from_player & 1u) * 0x6a2u;
                uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, ADDR(Place_LinkKind) + at * 2u) & 0x0fu);
                return (slot & 0xffff0000u) | (uint32_t)kind;
            }
            last = link;
        }
    }

    return last & 0xffff0000u;
}
