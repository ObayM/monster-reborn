#include "../decomp.h"

/* static initializer: allocates a 4-byte object with a vtable and sets up a circular list head at 0x5f33d0 */
GAME_FN(0x47b580, CDECLCALL, void, sub_47b580_47b580, (void)) {
    uint32_t *p = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
    if (p != NULL) {
        *p = 0x5db9d4;
    } else {
        p = NULL;
    }
    GAME_VAR(uint32_t *, 0x5f33d4) = p;
    GAME_VAR(uint32_t, 0x5f33d0) = 0x5db9cc;
    GAME_VAR(uint32_t, 0x5f33dc) = 0x5f33d0;
    GAME_VAR(uint32_t, 0x5f33d8) = 0x5f33d0;
}
