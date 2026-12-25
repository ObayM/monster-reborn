#include "../decomp.h"

/* destructor of a composite object: resets vtables, releases the shared static objects when the instance count hits zero, tears down members, then calls the base destructor */
GAME_FN(0x441490, THISCALL, uint32_t, DiscardDialog_Destruct, (uint32_t self)) {
    uint32_t p, s, b, q;
    uint8_t c;

    FIELD(uint32_t, self, 0xe8) = ADDR(CardArt_Vtable);
    GAME_VAR(int32_t, ADDR(CardArt_Users)) = GAME_VAR(int32_t, ADDR(CardArt_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(CardArt_Users)) == 0) {
        p = (uint32_t)CardArt_FullList;
        if (p != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0x34), p, 1);
            CardArt_FullList = (Layout *)(0);
        }
        p = (uint32_t)CardArt_MiniList;
        if (p != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0x34), p, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    s = self + 0x5c;
    CALL(String_Tidy, s + 0x7c, 1);
    FIELD(uint32_t, s, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), s, 0x7fffffff);
    b = s + 0x5c;
    CALL(OwnVec_DeleteAll, b);
    CALL(OwnVec_Clear, b);
    CALL(AssetList_Destruct, s);

    b = self + 0x48;
    q = b + 4;
    FIELD(uint32_t, q, 0) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, q);
    FIELD(uint32_t, q, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, b, 0) = ADDR(TextLayoutRef_BaseVtable);

    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
