#include "../types/audio_reader.h"

/* Builds a temporary shared reference around a newly created Module, passes it to the factory's
 * ADD_PLUGIN slot, then releases the reference again. */
GAME_FN(0x48eb20, THISCALL, uint32_t, AudioReaderFactory_LoadPlugin, (void *self, uint32_t path)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    SharedRef *ref = (SharedRef *)(frame + 0xc);

    CALL(Lockable_Enter, &PluginLock);

    Module *module = (Module *)CALL(Mem_Alloc, sizeof(Module));
    *(Module **)(frame + 0x8) = module;
    if (module) module = (Module *)CALL(Module_Construct, module, path);

    ref->obj = module;
    ref->vtbl = ADDR(ModuleRef_Vtable);
    ref->next = ref->prev = ref;

    VCALL(self, READERFACTORY_ADD_PLUGIN, ref);

    ref->vtbl = ADDR(ModuleRef_Vtable);

    SHARED_REF_LEAVE(ref, {
        void *object = ref->obj;
        if (object) {
            uint32_t object_vtable = *(uint32_t *)object;
            CALL_THIS(*(uint32_t *)object_vtable, object, 1u);
        }
    })
    ref->vtbl = ADDR(BaseRef_Vtable);

    return CALL(Lockable_Leave, &PluginLock);
}
