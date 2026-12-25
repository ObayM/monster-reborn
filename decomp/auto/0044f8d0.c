#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0xa8, resets sub-objects, drops shared globals when the instance count hits zero, then calls base cleanup */
GAME_FN(0x44f8d0, THISCALL, uint32_t, SummonEffect_Destruct, (uint32_t this_)) {
    uint32_t esi = this_ + 0x28;
    uint32_t edi;
    uint32_t p = FIELD(uint32_t, this_, 0xa8);

    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, esi, 0x80) = 0;
    FIELD(uint32_t, esi, 0x84) = 0;
    FIELD(uint32_t, esi, 0x88) = 0;
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), esi, 0x7fffffff);

    edi = esi + 0x5c;
    CALL(OwnVec_Erase, edi, FIELD(uint32_t, esi, 0x60), FIELD(uint32_t, esi, 0x64));
    CALL(OwnVec_Clear, edi);
    CALL(AssetList_Destruct, esi);

    FIELD(uint32_t, this_, 0x24) = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        uint32_t o = (uint32_t)CardArt_FullList;
        if (o != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)o)[0x34 / 4], o, 1);
            CardArt_FullList = (Layout *)(0);
        }
        o = (uint32_t)CardArt_MiniList;
        if (o != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)o)[0x34 / 4], o, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }
    return CALL(ScreenObject_Destruct, this_);
}
