#include "../decomp.h"

GAME_FN(0x578b80, CDECLCALL, uint32_t, Deck_BanishTop, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = (param_1 != 0 ? 0x8000u : 0u) | 0x62u;
    return CALL(Event_Post, id, param_2, 1, 0);
}
