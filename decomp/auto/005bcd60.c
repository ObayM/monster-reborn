#include "../decomp.h"

GAME_FN(0x5bcd60, CDECLCALL, uint32_t, Question_AskWith,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    int32_t count = (int32_t)param4;
    uint32_t bytes;
    uint32_t old;
    uint32_t value;

    if (count > 8) {
        count = 8;
    }

    old = GAME_VAR(uint32_t, Question_State);
    value = ((((param2 & 0x3f) << 1) | (param1 & 1)) << 2) | (old & 0xfe03);
    GAME_VAR(uint16_t, Question_State) = (uint16_t)value;

    bytes = (uint32_t)count * 2u;
    CALL(MemCopy, 0xa57812, param3, bytes);
    return CALL(Question_Start);
}
