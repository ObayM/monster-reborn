#include "../types/duel.h"

GAME_FN(0x591ca0, CDECLCALL, uint32_t, Fusion_MaterialId, (uint32_t player, uint32_t material)) {
    if ((material & 0x8000u) != 0) {
        return PLAYER_OF(player)->hand[material & 0xfff].id;
    }
    if ((material & 0x4000u) != 0) {
        return PLACE_OF(player, material & 0xfff)->card.id;
    }
    return material & 0xffff0000u;
}
