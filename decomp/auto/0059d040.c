#include "../decomp.h"

GAME_FN(0x59d040, CDECLCALL, void, Player_PayChainEnergy, (uint32_t param_1)) {
    int32_t n = (int32_t)CALL(Field_CountActiveBoth, 0x436);
    if (n > 0) {
        uint32_t flags = (param_1 != 0 ? 0x8000u : 0u) | 0x1eu;
        CALL(Event_Post, flags, 0x436, 1, 0);
        CALL(Player_PayLife, param_1, (uint32_t)(n * 500));
    }
}
