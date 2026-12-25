#include "../types/std.h"

/* destructor: releases a ref-counted string, tears down embedded sub-objects and resets vtables */
GAME_FN(0x46eb80, THISCALL, void, DetailBar_Destruct, (uint8_t *self)) {
    uint32_t text = FIELD(uint32_t, self, 0xe4);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    FIELD(uint32_t, self, 0x64) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x64, 0x7fffffff);

    {
        uint32_t last = FIELD(uint32_t, self, 0xc8);
        uint32_t first = FIELD(uint32_t, self, 0xc4);
        CALL(OwnVec_Erase, self + 0xc0, first, last);
    }
    CALL(OwnVec_Clear, self + 0xc0);
    CALL(AssetList_Destruct, self + 0x64);

    FIELD(uint32_t, self, 0x00) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x04) = ADDR(MouseRef_Vtable);

    SharedRef *ref = &FIELD(SharedRef, self, 0x04);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != 0) {
                uint32_t vtable = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vtable + 0x24), obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}
