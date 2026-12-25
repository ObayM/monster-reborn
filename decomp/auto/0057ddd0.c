#include "../decomp.h"

GAME_FN(0x57ddd0, CDECLCALL, uint32_t, Cost_LadyAssailant, (uint32_t param_1)) {
    uint32_t v = FIELD(uint8_t, param_1, 2) & 1;
    CALL(Deck_BanishTop, v, 3);
    return 1;
}
