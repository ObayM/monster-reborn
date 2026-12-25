#include "../decomp.h"

/* one-shot cleanup of a global container and reference-counted allocation */
GAME_FN(0x4a9c30, THISCALL, void, Surface_DestructRegistry, (uint32_t self)) {
    if (Surface_RegistryFreed & 1) return;
    Surface_RegistryFreed |= 1;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(Surface_Registry);

    uint32_t head = Surface_RegistryHead;
    CALL(SurfaceSet_EraseRange, ADDR(Surface_Registry), slot, *(uint32_t *)head, head);

    CALL(Mem_Free, Surface_RegistryHead);
    Surface_RegistryHead = 0;
    Surface_RegistryCount = 0;

    CALL(CritSec_Enter, slot);

    if (--Surface_RegistryNilUsers == 0) {
        CALL(Mem_Free, Surface_RegistryNil);
        Surface_RegistryNil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, slot);
}
