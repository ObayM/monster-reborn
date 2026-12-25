#include "../decomp.h"

/* calls ThreadTable_FindCurrent_494680 then invokes method at offset 0x50 of the result, forwarding the original argument */
GAME_FN(0x493fe0, CDECLCALL, uint32_t, sub_493fe0, (uint32_t param))
{
    uint32_t obj = CALL(ThreadTable_FindCurrent_494680, param);
    return CALL(List_PushBack_567300, obj + 0x50, param);
}
