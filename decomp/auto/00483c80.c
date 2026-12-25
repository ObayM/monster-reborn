#include "../decomp.h"

/* Destructor-like cleanup: releases a refcounted object, resets vtable, destroys a vector and calls base teardown */
GAME_FN(0x483c80, THISCALL, uint32_t, DuelEndBanner_Destruct, (uint8_t *self)) {
    uint8_t *list = self + 0x18;

    uint32_t text = FIELD(uint32_t, self, 0x98);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }

    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint32_t image_last = FIELD(uint32_t, self, 0x7c);
    uint32_t image_first = FIELD(uint32_t, self, 0x78);
    uint32_t image = image_first;
    for (; image != image_last; image += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)image, 0);
    }
    FIELD(uint32_t, self, 0x7c) = image_first;

    /* the vector teardown runs over the elements a second time */
    uint32_t again_last = FIELD(uint32_t, self, 0x78);
    uint32_t again_first = image_first;
    for (; again_last != again_first; again_last += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)again_last, 0);
    }

    uint32_t images = FIELD(uint32_t, self, 0x78);
    CALL(Mem_Free, images);
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}
