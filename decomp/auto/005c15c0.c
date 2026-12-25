#include "../decomp.h"

/* returns nonzero if the pointer stored at *p is non-null and its first dword equals the magic tag 0x57331002 */
GAME_FN(0x5c15c0, CDECLCALL, uint32_t, Music_IsSlotValid, (uint32_t *p)) {
    uint32_t q = *p;
    if (q == 0) {
        return 0;
    }
    return (q & 0xffffff00u) | (*(uint32_t *)q == 0x57331002u ? 1u : 0u);
}
