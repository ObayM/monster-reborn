#include "../decomp.h"

/* forwards two arguments to Text_AppendNumber and returns its result */
GAME_FN(0x5bdf20, CDECLCALL, uint32_t, Text_AppendDecimal, (uint32_t a, uint32_t b)) {
    return CALL(Text_AppendNumber, a, b);
}
