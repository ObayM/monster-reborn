#include "../decomp.h"

/* the place this card is equipped to or works on, 0xffff if none */
GAME_FN(0x56fb40, CDECLCALL, uint32_t, Place_AttachedTo, (uint32_t player, uint32_t place))
{
    uint32_t table_index = place * 0x24u + (player & 1u) * 0x351u;

    if ((*(uint32_t *)(ADDR(Place_Card) + table_index * 4u) & 0xfffu) != 0u) {
        uint32_t from_player;
        for (from_player = 0; (int32_t)from_player < 2; from_player++) {
            uint32_t from_place;
            for (from_place = 0; from_place <= 10u; from_place++) {
                int32_t link = (int32_t)CALL(Place_FindLink, from_player, from_place, player, place);
                if (link >= 0) {
                    return (from_place << 8) | from_player;
                }
            }
        }
    }
    return 0xffffu;
}
