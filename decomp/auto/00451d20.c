#include "../decomp.h"

/* Releases the name string and picture list, then tears down the base classes. */
GAME_FN(0x451d20, THISCALL, uint32_t, DuelEndEffect_Destruct, (uint32_t self)) {
    uint32_t layout = self + 0x1c;
    uint32_t name_text = FIELD(uint32_t, self, 0x9c);
    uint32_t begin, end, it, stop;

    if (name_text != 0) {
        uint8_t users = FIELD(uint8_t, name_text - 1, 0);

        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            users--;
            FIELD(uint8_t, name_text - 1, 0) = users;
        }
    }
    FIELD(uint32_t, layout, 0x80) = 0;
    FIELD(uint32_t, layout, 0x84) = 0;
    FIELD(uint32_t, layout, 0x88) = 0;
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);

    begin = FIELD(uint32_t, layout, 0x60);
    end = FIELD(uint32_t, layout, 0x64);
    it = begin;
    stop = FIELD(uint32_t, layout, 0x64);
    (void)end;
    while (it != stop) {
        CALL(OwnedPtr_Delete, it, 0);
        it += 8;
    }
    FIELD(uint32_t, layout, 0x64) = begin;

    it = FIELD(uint32_t, layout, 0x60);
    while (it != begin) {
        CALL(OwnedPtr_Delete, it, 0);
        it += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, layout, 0x60));
    FIELD(uint32_t, layout, 0x60) = 0;
    FIELD(uint32_t, layout, 0x64) = 0;
    FIELD(uint32_t, layout, 0x68) = 0;
    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}
