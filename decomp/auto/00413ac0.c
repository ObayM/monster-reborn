#include "../decomp.h"

/* writes 0 to the dword at offset 0x10 of the object pointed to by the global at 0x5f2fc4 */
GAME_FN(0x413ac0, CDECLCALL, uint32_t, sub_413ac0, (void)) {
    uint32_t p = GAME_VAR(uint32_t, 0x5f2fc4);
    *(uint32_t *)(p + 0x10) = 0;
    return p;
}
