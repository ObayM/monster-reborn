#include "../decomp.h"

/* returns nonzero if the object referenced by *param is in a usable/active state */
GAME_FN(0x5c15e0, CDECLCALL, uint32_t, State_IsUsable_5c15e0, (uint32_t *param)) {
    uint32_t eax;

    eax = CALL_CDECL(0x5c1a30, param);
    if ((int32_t)eax < 0) {
        return eax & 0xffffff00u;
    }

    eax = *param;
    if (GAME_VAR(uint32_t, 0xa538bc) == eax) {
        return eax & 0xffffff00u;
    }

    if (GAME_VAR(uint32_t, 0xa538a8) == eax) {
        uint32_t ecx = GAME_VAR(uint32_t, 0x0a538ac);
        if (ecx != 0) {
            uint32_t vtbl = *(uint32_t *)ecx;
            eax = CALL_THIS(*(uint32_t *)(vtbl + 0x1c), (void *)ecx);
            if ((eax & 0xff) != 0) {
                return eax & 0xffffff00u;
            }
        }
    }
    return (eax & 0xffffff00u) | 1u;
}
