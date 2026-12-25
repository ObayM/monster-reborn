#include "../decomp.h"

/* writes 0 to the dword at offset 0x10 of the object pointed to by the global at AttackDisplay_Instance */
GAME_FN(0x413ac0, CDECLCALL, uint32_t, AttackDisplay_Hide, (void)) {
    uint32_t p = (uint32_t)AttackDisplay_Instance;
    *(uint32_t *)(p + 0x10) = 0;
    return p;
}
