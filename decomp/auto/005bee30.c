#include "../decomp.h"

/* The computer's level at the very beginning, once per save. */
GAME_FN(0x5bee30, CDECLCALL, void, Level_Init, (void)) {
    if (Level_IsSet == 0) {
        uint8_t level = (uint8_t)(1 - (uint8_t)(GAME_VAR(uint8_t, 0xa54db4) << 1));
        GAME_VAR(uint8_t, 0xa54db3) = level;
        GAME_VAR(uint8_t, 0xa54db2) = level;
        GAME_VAR(uint8_t, 0xa54db4) = (uint8_t)CALL(Trunk_HasOlderCards);
        Save_UseForbiddenList = 0;
        Level_IsSet = 1;
    }
}
