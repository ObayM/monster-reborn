#include "../decomp.h"

/* returns nonzero if the object referenced by *param is in a usable/active state */
GAME_FN(0x5c15e0, CDECLCALL, uint32_t, Music_IsStopped, (uint32_t *param)) {
    uint32_t eax;

    eax = CALL(Music_GetIndex, param);
    if ((int32_t)eax < 0) {
        return eax & 0xffffff00u;
    }

    eax = *param;
    if (Music_Queued == eax) {
        return eax & 0xffffff00u;
    }

    if ((uint32_t)Music_Current == eax) {
        uint32_t ecx = Music_Stream;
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
