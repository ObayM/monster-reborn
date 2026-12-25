#include "../decomp.h"

/* Destructor: resets vtables, releases refcounted string at 0xa0, clears/frees the container at 0x80, calls base cleanups */
GAME_FN(0x450910, THISCALL, uint32_t, ShowCardEffect_Destruct, (uint8_t *self)) {
    uint32_t count;
    uint32_t obj;
    uint32_t begin;
    uint32_t it;

    *(uint32_t *)(self + 0x130) = ADDR(CardArt_Vtable);

    count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        obj = (uint32_t)CardArt_FullList;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0x34 / 4], (uint32_t *)obj, 1);
            CardArt_FullList = (Layout *)(0);
        }
        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0x34 / 4], (uint32_t *)obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    CALL(Surface_Destruct, (uint32_t *)(self + 0xac));

    obj = *(uint32_t *)(self + 0xa0);
    if (obj != 0) {
        uint8_t c = *(uint8_t *)(obj - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, obj - 1);
        } else {
            *(uint8_t *)(obj - 1) = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0xa0) = 0;
    *(uint32_t *)(self + 0xa4) = 0;
    *(uint32_t *)(self + 0xa8) = 0;

    *(uint32_t *)(self + 0x20) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t *)(self + 0x20), 0x7fffffff);

    begin = *(uint32_t *)(self + 0x80);
    CALL_THIS(AT_OwnVec_DestroyRange, (uint32_t *)(self + 0x7c), begin, *(uint32_t *)(self + 0x84));
    *(uint32_t *)(self + 0x84) = begin;
    it = *(uint32_t *)(self + 0x80);
    while (it != begin) {
        CALL(OwnedPtr_Delete, (uint8_t *)it, 0);
        it += 8;
    }

    CALL(Mem_Free, *(uint32_t *)(self + 0x80));
    *(uint32_t *)(self + 0x80) = 0;
    *(uint32_t *)(self + 0x84) = 0;
    *(uint32_t *)(self + 0x88) = 0;

    CALL(AssetList_Destruct, (uint32_t *)(self + 0x20));
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
