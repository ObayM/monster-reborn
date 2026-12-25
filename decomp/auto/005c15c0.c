#include "../decomp.h"

/* returns nonzero if the pointer stored at *handle is non-null and its first dword equals the magic tag 0x57331002 */
GAME_FN(0x5c15c0, CDECLCALL, uint32_t, Music_IsSlotValid, (uint32_t *handle)) {
    uint32_t obj = *handle;
    if (obj == 0) {
        return 0;
    }
    return (obj & 0xffffff00u) | (*(uint32_t *)obj == 0x57331002u ? 1u : 0u);
}
