#include "../decomp.h"

/* Decode a handle: returns its index if the type nibble is 1 and index is below the global count, else -1 */
GAME_FN(0x5c0f00, CDECLCALL, uint32_t, Handle_GetIndex, (uint32_t *handle)) {
    uint32_t v = *handle;
    int32_t idx;
    if ((v & 0xf0000000) != 0x10000000) {
        return 0xffffffff;
    }
    idx = (int32_t)(v & 0xfff);
    if (idx >= (int32_t)CALL(GetGlobal_a53880)) {
        return 0xffffffff;
    }
    return (uint32_t)idx;
}
