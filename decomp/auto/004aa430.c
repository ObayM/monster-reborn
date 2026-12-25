#include "../decomp.h"

/* iterate the global list: call vfunc 0xd0 on flagged objects, then on all objects */
GAME_FN(0x4aa430, CDECLCALL, uint32_t, Surface_RestoreAll, (void)) {
    uint32_t it;
    uint32_t head;

    head = Surface_RegistryHead;
    it = FIELD(uint32_t, (void *)head, 0);
    while (it != Surface_RegistryHead) {
        uint32_t obj = FIELD(uint32_t, (void *)it, 0xc);
        if (FIELD(uint8_t, (void *)obj, 0x54) != 0) {
            CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)obj, 0), 0xd0), obj);
        }
        CALL(SurfaceSet_IterNext, &it);
    }
    head = Surface_RegistryHead;
    it = FIELD(uint32_t, (void *)head, 0);
    while (it != Surface_RegistryHead) {
        uint32_t obj = FIELD(uint32_t, (void *)it, 0xc);
        CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)obj, 0), 0xd0), obj);
        CALL(SurfaceSet_IterNext, &it);
    }
    return 0;
}
