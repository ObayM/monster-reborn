#include "../decomp.h"

/* constructor for a shared-ref style node: sets vtable, stores obj, and either self-links (flag set) or clears the links */
GAME_FN(0x480180, THISCALL, void *, SharedRef_ConstructLayer, (uint32_t *self, uint32_t obj, uint32_t flag)) {
    uint8_t f = (uint8_t)flag;
    self[1] = obj;
    self[0] = ADDR(SharedRef_LayerVtable);
    if (f != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return self;
    }
    self[3] = 0;
    self[2] = 0;
    return self;
}
