#include "../decomp.h"

/* Destructor-like cleanup of a composite game object and its subobjects. */
GAME_FN(0x441960, THISCALL, uint32_t, RitualDialog_Destruct, (void *self)) {
    uint8_t *base = (uint8_t *)self;
    uint32_t p = FIELD(uint32_t, base, 0x168);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(uint32_t)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(p - 1));
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x168) = 0;
    FIELD(uint32_t, base, 0x16c) = 0;
    FIELD(uint32_t, base, 0x170) = 0;
    FIELD(uint32_t, base, 0xe8) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base + 0xe8, 0x7fffffff);
    CALL(OwnVec_Erase, base + 0x144,
              FIELD(uint32_t, base, 0x148),
              FIELD(uint32_t, base, 0x14c));
    CALL(OwnVec_Clear, base + 0x144);
    CALL(AssetList_Destruct, base + 0xe8);
    CALL(String_Tidy, base + 0xd8, 1);
    FIELD(uint32_t, base, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base + 0x5c, 0x7fffffff);
    CALL(OwnVec_DeleteAll, base + 0xb8);
    CALL(OwnVec_Clear, base + 0xb8);
    CALL(AssetList_Destruct, base + 0x5c);
    FIELD(uint32_t, base, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, base + 0x4c);
    FIELD(uint32_t, base, 0x4c) = ADDR(SharedRef_BaseVtable);
    FIELD(uint32_t, base, 0x48) = ADDR(TextLayoutRef_BaseVtable);
    CALL(String_Tidy, base + 0x34, 1);
    FIELD(uint32_t, base, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, base);
}
