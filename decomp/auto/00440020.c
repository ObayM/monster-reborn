#include "../decomp.h"

/* Destroys the object's owned arrays, subobjects and string references, then resets its vtable and base state. */
GAME_FN(0x440020, THISCALL, uint32_t, ChoiceDialog_Destruct, (uint8_t *self)) {
    uint8_t *it = (uint8_t *)FIELD(uint32_t, self, 0xf8);
    uint8_t *end = (uint8_t *)FIELD(uint32_t, self, 0xfc);

    while (it != end) {
        uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, it, 0);
        CALL_THIS(vtbl[0], (void *)it, 0);
        it += 0x10;
    }

    CALL(Mem_Free, FIELD(uint32_t, self, 0xf8));
    FIELD(uint32_t, self, 0xf8) = 0;
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;

    CALL(String_Tidy, (void *)(self + 0xd8), 1);

    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (void *)(self + 0x5c), 0x7fffffff);

    CALL(OwnVec_DeleteAll, (void *)(self + 0xb8));
    CALL(OwnVec_Clear, (void *)(self + 0xb8));
    CALL(AssetList_Destruct, (void *)(self + 0x5c));

    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, (void *)(self + 0x4c));
    FIELD(uint32_t, self, 0x4c) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);

    {
        uint32_t p = FIELD(uint32_t, self, 0x38);
        if (p != 0) {
            uint8_t c = *(uint8_t *)(p - 1);
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, p - 1);
            } else {
                *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;

    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
