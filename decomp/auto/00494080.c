#include "../decomp.h"

/* Thunk for a global object's method: sets `this` to the global at PumpTasks_List and tail-calls Vector_Construct. */
GAME_FN(0x494080, CDECLCALL, uint32_t, PumpTasks_ConstructList, (void)) {
    return CALL(Vector_Construct, (void*)0x5f3490);
}
