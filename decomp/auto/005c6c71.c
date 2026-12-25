#include "../decomp.h"

/* runs the object's cleanup callback (if any) with the object's context pointer */
GAME_FN(0x5c6c71, CDECLCALL, void, Obj_RunCleanup, (uint32_t obj)) {
    if (obj == 0) return;
    uint32_t cleanup = FIELD(uint32_t, FIELD(uint32_t, obj, 0x1c), 4);
    if (cleanup != 0)
        CALL_CDECL(0x5c326e, FIELD(uint32_t, obj, 0x18), cleanup);
}
