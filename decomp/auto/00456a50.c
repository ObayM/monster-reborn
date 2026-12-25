#include "../decomp.h"

/* releases a refcounted member, tears down a sub-object with a vector, then calls base destructors */
GAME_FN(0x456a50, THISCALL, uint32_t, DiceEffect_Destruct, (uint8_t *self)) {
    uint32_t text = FIELD(uint32_t, self, 0xa0);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x20, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x80);
    uint32_t end = FIELD(uint32_t, self, 0x84);
    for (uint32_t card = begin; card != end; card += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)card, 0);
    }
    FIELD(uint32_t, self, 0x84) = begin;

    uint32_t cur = FIELD(uint32_t, self, 0x80);
    for (; cur != begin; cur += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)cur, 0);
    }

    CALL(Mem_Free, FIELD(uint32_t, self, 0x80));
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x88) = 0;

    CALL(AssetList_Destruct, self + 0x20);
    return CALL(ScreenObject_Destruct, self);
}
