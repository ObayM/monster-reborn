#include "../decomp.h"

/* destructor: resets vtable, calls SoftCursor_SetActive(0), releases the shared-ref member at +0x14, then calls the base cleanup */
GAME_FN(0x54b510, THISCALL, uint32_t, SoftCursor_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(SoftCursor_Vtable);
    CALL(SoftCursor_SetActive, self, 0);
    uint8_t *ref = (uint8_t *)self + 0x14;
    FIELD(uint32_t, ref, 0) = ADDR(SharedRef_LayerVtable);
    uint8_t *next = FIELD(uint8_t *, ref, 8);
    if (next) {
        if (next == ref) {
            void *obj = FIELD(void *, ref, 4);
            if (obj) {
                CALL_THIS(*(uint32_t *)FIELD(uint32_t, obj, 0), obj, 1);
            }
        } else {
            FIELD(uint32_t, next, 0xc) = FIELD(uint32_t, ref, 0xc);
            FIELD(uint32_t, FIELD(uint8_t *, ref, 0xc), 8) = FIELD(uint32_t, ref, 8);
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 8) = 0;
    }
    FIELD(uint32_t, ref, 4) = 0;
    FIELD(uint32_t, ref, 0) = ADDR(SharedRef_BaseVtable);
    return CALL(OverHook_Destruct, self);
}
