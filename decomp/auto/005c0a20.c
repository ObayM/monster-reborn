#include "../decomp.h"

/* dereferences a pointer-to-pointer and tests whether the object's first dword is the tag 0x57331001 */
GAME_FN(0x5c0a20, CDECLCALL, uint32_t, Sfx_IsEntryValid, (uint32_t *param_1)) {
    uint32_t *p = (uint32_t *)*param_1;
    if (p == 0) {
        return 0;
    }
    return ((uint32_t)p & 0xffffff00u) | (uint32_t)(*p == 0x57331001u);
}
