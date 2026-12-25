#include "../types/image_list.h"

/* Tears a SpinLabel down: releases the layout's name and its loaded pictures, then the base parts. */
GAME_FN(0x455ed0, THISCALL, uint32_t, SpinLabel_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x14);

    uint32_t text = FIELD(uint32_t, self, 0x94);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, self, 0x74);
    uint32_t last = FIELD(uint32_t, self, 0x78);
    uint32_t entry;
    for (entry = first; entry != last; entry += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)entry, 0);
    }
    FIELD(uint32_t, self, 0x78) = first;

    for (entry = FIELD(uint32_t, self, 0x74); entry != first; entry += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)entry, 0);
    }

    uint32_t images = FIELD(uint32_t, self, 0x74);
    CALL(Mem_Free, images);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}
