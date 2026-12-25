#include "../types/duel.h"

GAME_FN(0x574990, CDECLCALL, uint32_t, Place_LinkEquip, (uint32_t player, uint32_t from, uint32_t to)) {
    return CALL(Place_LinkCard, player, from, to, LINK_EQUIP);
}
