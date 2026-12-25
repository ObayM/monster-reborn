#include "../decomp.h"

GAME_FN(0x5be140, CDECLCALL, void, Language_Set, (int16_t param_1)) {
    GAME_VAR(uint16_t, Language_Current) = param_1;
}
