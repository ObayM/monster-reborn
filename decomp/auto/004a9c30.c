#include "../decomp.h"

/* one-shot cleanup of a global container and reference-counted allocation */
GAME_FN(0x4a9c30, THISCALL, void, Surface_DestructRegistry, (uint32_t self)) {
    uint8_t flag;
    uint32_t *slot;
    uint32_t p;
    uint32_t first;

    flag = Surface_RegistryFreed;
    if (flag & 1) return;
    Surface_RegistryFreed = (uint8_t)(flag | 1);

    slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(Surface_Registry);

    p = Surface_RegistryHead;
    first = *(uint32_t *)p;
    CALL(SurfaceSet_EraseRange, (void *)0x005f6d78, slot, first, p);

    p = Surface_RegistryHead;
    CALL(Mem_Free, p);

    Surface_RegistryHead = 0;
    Surface_RegistryCount = 0;

    CALL(CritSec_Enter, slot);

    {
        uint32_t count = Surface_RegistryNilUsers - 1;
        Surface_RegistryNilUsers = count;
        if (count == 0) {
            uint32_t q = Surface_RegistryNil;
            CALL(Mem_Free, q);
            Surface_RegistryNil = 0;
        }
    }

    CALL_THIS(AT_CritSec_Leave, slot);
}
