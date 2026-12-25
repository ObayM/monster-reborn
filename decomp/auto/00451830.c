#include "../decomp.h"

/* frees the picture list's name string and its loaded images, then the base objects */
GAME_FN(0x451830, THISCALL, uint32_t, DuelStartEffect_Destruct, (uint32_t this_)) {
    uint32_t list = this_ + 0x14;
    uint32_t name_text = FIELD(uint32_t, this_, 0x94);

    if (name_text != 0) {
        uint8_t users = FIELD(uint8_t, name_text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            FIELD(uint8_t, name_text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, list, 0x80) = 0;
    FIELD(uint32_t, list, 0x84) = 0;
    FIELD(uint32_t, list, 0x88) = 0;
    FIELD(uint32_t, list, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, list, 0x60);
    uint32_t last = FIELD(uint32_t, list, 0x64);
    for (uint32_t slot = first; slot != last; slot += 8) {
        CALL(OwnedPtr_Delete, slot, 0);
    }
    FIELD(uint32_t, list, 0x64) = first;
    for (uint32_t slot = FIELD(uint32_t, list, 0x60); slot != first; slot += 8) {
        CALL(OwnedPtr_Delete, slot, 0);
    }
    CALL(Mem_Free, FIELD(uint32_t, list, 0x60));
    FIELD(uint32_t, list, 0x60) = 0;
    FIELD(uint32_t, list, 0x64) = 0;
    FIELD(uint32_t, list, 0x68) = 0;
    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, this_);
}
