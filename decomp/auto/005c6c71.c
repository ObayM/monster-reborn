#include "../decomp.h"

/* runs the object's cleanup callback (if any) with the object's context pointer */
GAME_FN(0x5c6c71, CDECLCALL, void, Obj_RunCleanup_5c6c71, (uint32_t obj)) {
    uint32_t cb;

    if (obj != 0) {
        cb = *(uint32_t *)(*(uint32_t *)(obj + 0x1c) + 4);
        if (cb != 0) {
            (void)CALL_CDECL(0x5c326e, *(uint32_t *)(obj + 0x18), cb);
        }
    }
}
