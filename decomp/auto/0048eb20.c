#include "../decomp.h"

/* Builds a temporary shared reference around a newly created object, passes it to this->vtable[2], then releases it. */
GAME_FN(0x48eb20, THISCALL, uint32_t, AudioReaderFactory_LoadPlugin, (uint32_t self, uint32_t path)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t memory;
    uint32_t module;
    uint32_t ref;
    uint32_t vtable;
    uint32_t next;
    uint32_t prev;
    uint32_t prev2;
    uint32_t next2;
    uint32_t object;
    uint32_t object_vtbl;

    CALL(Lockable_Enter, (uint8_t *)ADDR(PluginLock));

    memory = CALL(Mem_Alloc, 0x18u);
    FIELD(uint32_t, frame, 0x8) = memory;
    if (memory != 0) {
        module = (uint32_t)CALL(Module_Construct, (void *)(uintptr_t)memory, path);
    } else {
        module = 0;
    }
    FIELD(uint32_t, frame, 0x10) = module;

    ref = (uint32_t)(uintptr_t)(frame + 0xc);
    FIELD(uint32_t, frame, 0xc) = ADDR(ModuleRef_Vtable);
    FIELD(uint32_t, frame, 0x18) = ref;
    FIELD(uint32_t, frame, 0x14) = ref;

    vtable = FIELD(uint32_t, (void *)(uintptr_t)self, 0);
    CALL_THIS(((uint32_t *)(uintptr_t)vtable)[2], (void *)(uintptr_t)self,
              (void *)(uintptr_t)ref);

    FIELD(uint32_t, frame, 0xc) = ADDR(ModuleRef_Vtable);

    next = FIELD(uint32_t, frame, 0x14);
    if (next != 0) {
        if (next == ref) {
            object = FIELD(uint32_t, frame, 0x10);
            if (object != 0) {
                object_vtbl = FIELD(uint32_t, (void *)(uintptr_t)object, 0);
                CALL_THIS(((uint32_t *)(uintptr_t)object_vtbl)[0], (void *)(uintptr_t)object, 1u);
            }
        } else {
            prev = FIELD(uint32_t, frame, 0x18);
            FIELD(uint32_t, (void *)(uintptr_t)next, 0xc) = prev;
            prev2 = FIELD(uint32_t, frame, 0x18);
            next2 = FIELD(uint32_t, frame, 0x14);
            FIELD(uint32_t, (void *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x14) = 0;
    }

    FIELD(uint32_t, frame, 0x10) = 0;
    FIELD(uint32_t, frame, 0xc) = ADDR(BaseRef_Vtable);

    return CALL(Lockable_Leave, ADDR(PluginLock));
}
