#include "../decomp.h"

/* the "flag 4" test of the codepage tables */
GAME_FN(0x5ce5ed, CDECLCALL, uint32_t, Char_TestFlag4, (uint32_t ch)) {
    return CALL(Char_TestTables, ch, 0, 4);
}
