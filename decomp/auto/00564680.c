#include "../decomp.h"

GAME_FN(0x564680, STDCALL, uint32_t, Text_AtEnd, (uint32_t param_1)) {
    return CALL(Parse_SkipSpace, param_1);
}
