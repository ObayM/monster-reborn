#include "../decomp.h"

/* Looks up a record sub-block and, when found, passes it to TimedObj_Init */
GAME_FN(0x41cea0, CDECLCALL, uint32_t, sub_41cea0, (int32_t index, uint32_t kind)) {
    uint32_t subBlock = CALL(Record_GetSubBlock, index, kind);
    if (subBlock != 0) {
        return CALL(TimedObj_Init, subBlock);
    }
    return 0;
}
