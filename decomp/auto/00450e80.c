#include "../decomp.h"

/* Tears down the break effect: the card art, the effect's name, every loaded picture, then the base objects */
GAME_FN(0x450e80, THISCALL, uint32_t, BreakEffect_Destruct, (uint8_t *self)) {
    uint32_t first;
    uint32_t last;
    uint32_t slot;
    uint32_t name;
    uint8_t *users;
    uint8_t uses;
    uint32_t pictures;

    CALL(CardArt_Destruct, self + 0xac);

    name = FIELD(uint32_t, self, 0xa0);
    if (name != 0) {
        users = (uint8_t *)(name - 1);
        uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }

    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;

    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x20, 0x7fffffff);

    first = FIELD(uint32_t, self, 0x80);
    last = FIELD(uint32_t, self, 0x84);

    slot = first;
    while (slot != last) {
        CALL(OwnedPtr_Delete, (uint8_t *)slot, 0);
        slot += 8;
    }

    FIELD(uint32_t, self, 0x84) = first;

    slot = FIELD(uint32_t, self, 0x80);
    while (slot != first) {
        CALL(OwnedPtr_Delete, (uint8_t *)slot, 0);
        slot += 8;
    }

    pictures = FIELD(uint32_t, self, 0x80);
    CALL(Mem_Free, (uint8_t *)pictures);

    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x88) = 0;

    CALL(AssetList_Destruct, self + 0x20);
    return CALL(ScreenObject_Destruct, self);
}
