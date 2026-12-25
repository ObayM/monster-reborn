#include "../decomp.h"

/* Builds a temporary shared reference around a newly created object, passes it to this->vtable[2], then releases it. */
GAME_FN(0x48eb20, THISCALL, uint32_t, AudioReaderFactory_LoadPlugin, (uint32_t self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t alloc;
    uint32_t obj;
    uint32_t ref_addr;
    uint32_t vtable;
    uint32_t next;
    uint32_t prev;
    uint32_t next2;
    uint32_t prev2;
    uint32_t o;
    uint32_t ovt;

    CALL(Lockable_Enter, (uint8_t *)0x5f3418);

    alloc = CALL(Mem_Alloc, 0x18u);
    FIELD(uint32_t, frame, 0x8) = alloc;
    if (alloc != 0) {
        obj = CALL(Module_Construct, (void *)(uintptr_t)alloc, arg);
    } else {
        obj = 0;
    }
    FIELD(uint32_t, frame, 0x10) = obj;

    ref_addr = (uint32_t)(uintptr_t)(frame + 0xc);
    FIELD(uint32_t, frame, 0xc) = ADDR(SharedRef_ModuleVtable);
    FIELD(uint32_t, frame, 0x18) = ref_addr;
    FIELD(uint32_t, frame, 0x14) = ref_addr;

    vtable = FIELD(uint32_t, (void *)(uintptr_t)self, 0);
    CALL_THIS(((uint32_t *)(uintptr_t)vtable)[2], (void *)(uintptr_t)self,
              (void *)(uintptr_t)ref_addr);

    FIELD(uint32_t, frame, 0xc) = ADDR(SharedRef_ModuleVtable);

    next = FIELD(uint32_t, frame, 0x14);
    if (next != 0) {
        if (next == ref_addr) {
            o = FIELD(uint32_t, frame, 0x10);
            if (o != 0) {
                ovt = FIELD(uint32_t, (void *)(uintptr_t)o, 0);
                CALL_THIS(((uint32_t *)(uintptr_t)ovt)[0], (void *)(uintptr_t)o, 1u);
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
    FIELD(uint32_t, frame, 0xc) = ADDR(SharedRef_BaseVtable);

    return CALL(Lockable_Leave, 0x5f3418u);
}
