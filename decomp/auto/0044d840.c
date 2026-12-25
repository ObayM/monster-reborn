#include "../decomp.h"

/* Releases the duel phase name's text and image list before the base screen object is destroyed. */
GAME_FN(0x44d840, THISCALL, uint32_t, DuelPhaseName_Destruct, (uint32_t self)) {
    uint32_t base = self + 0x10;
    uint32_t text = FIELD(uint32_t, self, 0x90);
    uint32_t first, last, cursor;

    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, base, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), base, 0x7fffffff);

    first = FIELD(uint32_t, base, 0x60);
    last = FIELD(uint32_t, base, 0x64);
    cursor = first;
    while (cursor != last) {
        CALL(OwnedPtr_Delete, cursor, 0);
        cursor += 8;
    }
    FIELD(uint32_t, base, 0x64) = first;
    cursor = FIELD(uint32_t, base, 0x60);
    last = first;
    while (cursor != last) {
        CALL(OwnedPtr_Delete, cursor, 0);
        cursor += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, base, 0x60));
    FIELD(uint32_t, base, 0x60) = 0;
    FIELD(uint32_t, base, 0x64) = 0;
    FIELD(uint32_t, base, 0x68) = 0;
    CALL(AssetList_Destruct, base);
    return CALL(ScreenObject_Destruct, self);
}
