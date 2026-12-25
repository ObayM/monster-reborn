#include "../decomp.h"

/* destructor body for a multiply-inherited UI object: resets vtables, tears down sub-objects, drops a shared static refcount */
GAME_FN(0x41b080, THISCALL, uint32_t, CardInfo_Destruct, (uint8_t *self)) {
    uint8_t *p_dc, *p_c8, *p_b8, *p_1c;
    uint32_t eax;

    FIELD(uint32_t, self, 0) = ADDR(CardInfo_Vtable);
    p_dc = self + 0xdc;
    FIELD(uint32_t, p_dc, 0) = 0x5da90c;
    CALL(Font_Destruct, p_dc + 0x80);
    CALL(Surface_Destruct, p_dc);

    p_c8 = self + 0xc8;
    FIELD(uint32_t, p_c8 + 4, 0) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, p_c8 + 4);
    FIELD(uint32_t, p_c8 + 4, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, p_c8, 0) = ADDR(TextLayoutRef_BaseVtable);

    p_b8 = self + 0xb8;
    FIELD(uint32_t, p_b8, 0) = 0x5da904;
    eax = FIELD(uint32_t, p_b8, 8);
    if (eax != 0) {
        if (eax == (uint32_t)p_b8) {
            uint32_t obj = FIELD(uint32_t, p_b8, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p_b8, 0xc);
            FIELD(uint32_t, eax, 0xc) = prev;
            FIELD(uint32_t, FIELD(uint32_t, p_b8, 0xc), 8) = FIELD(uint32_t, p_b8, 8);
        }
        FIELD(uint32_t, p_b8, 0xc) = 0;
        FIELD(uint32_t, p_b8, 8) = 0;
    }
    FIELD(uint32_t, p_b8, 4) = 0;
    FIELD(uint32_t, p_b8, 0) = ADDR(BaseRef_Vtable);

    eax = FIELD(uint32_t, self, 0xac);
    if (eax != 0) {
        uint8_t *hdr = (uint8_t *)(eax - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    p_1c = self + 0x1c;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;

    CALL(String_Tidy, p_1c + 0x7c, 1);
    FIELD(uint32_t, p_1c, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), p_1c, 0x7fffffff);
    CALL(OwnVec_DeleteAll, p_1c + 0x5c);
    CALL(OwnVec_Clear, p_1c + 0x5c);
    CALL(AssetList_Destruct, p_1c);

    FIELD(uint32_t, self, 0x18) = ADDR(CardArt_Vtable);

    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        uint32_t o = (uint32_t)CardArt_FullList;
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            CardArt_FullList = (Layout *)(0);
        }
        o = (uint32_t)CardArt_MiniList;
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
