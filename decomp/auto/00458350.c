#include "../decomp.h"

/* releases a shared buffer, resets an embedded member's vtable and clears its vector, then calls base cleanup */
GAME_FN(0x458350, THISCALL, uint32_t, BoardEffect_Destruct, (uint8_t *self)) {
    uint32_t begin, end, i, p;

    CALL(Surface_Destruct, (uint32_t *)(self + 0xb0));

    p = *(uint32_t *)(self + 0xa4);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0xa4) = 0;
    *(uint32_t *)(self + 0xa8) = 0;
    *(uint32_t *)(self + 0xac) = 0;

    *(uint32_t *)(self + 0x24) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t *)(self + 0x24), 0x7fffffff);

    begin = *(uint32_t *)(self + 0x84);
    end = *(uint32_t *)(self + 0x88);
    for (i = begin; i != end; i += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)i, 0);
    }
    *(uint32_t *)(self + 0x88) = begin;

    for (i = *(uint32_t *)(self + 0x84); i != begin; i += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)i, 0);
    }

    begin = *(uint32_t *)(self + 0x84);
    CALL(Mem_Free, begin);
    *(uint32_t *)(self + 0x84) = 0;
    *(uint32_t *)(self + 0x88) = 0;
    *(uint32_t *)(self + 0x8c) = 0;

    CALL(AssetList_Destruct, self + 0x24);
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
