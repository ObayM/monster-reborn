#include "../decomp.h"

GAME_FN(0x5ce5ed, CDECLCALL, uint32_t, Char_TestFlag4, (uint32_t param_1)) {
    return CALL(Char_TestTables, param_1, 0, 4);
}
