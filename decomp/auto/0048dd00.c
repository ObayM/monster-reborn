#include "../decomp.h"

GAME_FN(0x48dd00, CDECLCALL, void, Chat_AddLine, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(Duel_IsNetGame) != 0) {
        uint32_t self = GAME_VAR(uint32_t, 0x5f340c);
        CALL(sub_48da50, self, param_1, param_2);
    }
}
