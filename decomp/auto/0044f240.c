#include "../decomp.h"

/* destructor: frees the card art and the layout's name string, empties the layout's picture list, then the base classes */
GAME_FN(0x44f240, THISCALL, uint32_t, SetEffect_Destruct, (uint32_t self)) {
    uint32_t pictures = self + 0x20;
    uint32_t text, first, last, slot;
    uint8_t users;

    CALL(CardArt_Destruct, self + 0xac);

    text = FIELD(uint32_t, self, 0xa0);
    if (text != 0) {
        users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    first = FIELD(uint32_t, pictures, 0x60);
    last = FIELD(uint32_t, pictures, 0x64);
    for (slot = first; slot != last; slot += 8) {
        CALL(OwnedPtr_Delete, slot, 0);
    }
    FIELD(uint32_t, pictures, 0x64) = first;

    slot = FIELD(uint32_t, pictures, 0x60);
    while (slot != first) {
        CALL(OwnedPtr_Delete, slot, 0);
        slot += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, pictures, 0x60));
    FIELD(uint32_t, pictures, 0x60) = 0;
    FIELD(uint32_t, pictures, 0x64) = 0;
    FIELD(uint32_t, pictures, 0x68) = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
