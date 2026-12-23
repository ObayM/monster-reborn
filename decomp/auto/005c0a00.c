#include "../decomp.h"

/* looks up the table entry for a handle, or 0 when the handle is invalid */
GAME_FN(0x5c0a00, CDECLCALL, uint32_t, Handle_GetEntry_5c0a00, (uint32_t handle)) {
    int32_t idx = (int32_t)CALL_CDECL(0x5c0f00, handle);
    if (idx < 0) {
        return 0;
    }
    return *(uint32_t *)(GAME_VAR(uint32_t, 0xa53894) + (uint32_t)idx * 4);
}
