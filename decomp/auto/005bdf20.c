#include "../decomp.h"

/* forwards two arguments to Text_AppendNumber and returns its result */
GAME_FN(0x5bdf20, CDECLCALL, uint32_t, Text_AppendDecimal, (uint32_t dst, uint32_t value)) {
    return CALL(Text_AppendNumber, dst, value);
}
