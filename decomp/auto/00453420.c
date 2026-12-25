#include "../decomp.h"

/* releases the layout name and picture list before destroying the base subobjects */
GAME_FN(0x453420, THISCALL, uint32_t, ShuffleEffect_Destruct, (uint8_t *self)) {
    uint32_t text = FIELD(uint32_t, self, 0x98);
    if (text != 0) {
        uint32_t users = text - 1;
        uint8_t share_count = *(uint8_t *)users;
        if (share_count == 0 || share_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *(uint8_t *)users = (uint8_t)(share_count - 1);
        }
    }
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;

    uint8_t *subobjects = self + 0x18;
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), subobjects, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x78);
    uint32_t end = FIELD(uint32_t, self, 0x7c);
    for (uint32_t entry = begin; entry != end; entry += 8) {
        CALL(OwnedPtr_Delete, entry, 0);
    }
    FIELD(uint32_t, self, 0x7c) = begin;

    CALL(Mem_Free, begin);

    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    CALL(AssetList_Destruct, subobjects);
    return CALL(ScreenObject_Destruct, self);
}
