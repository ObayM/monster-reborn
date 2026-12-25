#include "../decomp.h"

/* Releases a referenced object, resets its sub-objects, and runs their cleanup destructors */
GAME_FN(0x445260, THISCALL, uint32_t, Prize_Destruct, (uint8_t *self)) {
    uint8_t *base = self + 0x4d8;
    uint32_t p = FIELD(uint32_t, self, 0x558);

    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, base, 0x80) = 0;
    FIELD(uint32_t, base, 0x84) = 0;
    FIELD(uint32_t, base, 0x88) = 0;

    FIELD(uint32_t, base, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), base, 0x7fffffff);

    CALL(OwnVec_Erase, base + 0x5c,
              FIELD(uint32_t, base, 0x60),
              FIELD(uint32_t, base, 0x64));
    CALL(OwnVec_Clear, base + 0x5c);
    CALL(AssetList_Destruct, base);
    CALL(Surface_Destruct, self + 0x458);
    CALL(Surface_Destruct, self + 0x3d8);

    FIELD(uint32_t, self, 0x3d4) = ADDR(CardArt_Vtable);

    uint32_t remaining = CardArt_Users - 1;
    CardArt_Users = remaining;

    if (remaining == 0) {
        uint32_t *obj = (uint32_t *)(uint32_t)CardArt_FullList;
        if (obj != 0) {
            uint32_t *vtbl = (uint32_t *)*obj;
            CALL_THIS(vtbl[0x34 / 4], obj, 1);
            CardArt_FullList = (Layout *)(0);
        }

        obj = (uint32_t *)(uint32_t)CardArt_MiniList;
        if (obj != 0) {
            uint32_t *vtbl = (uint32_t *)*obj;
            CALL_THIS(vtbl[0x34 / 4], obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    CALL(Array_DestructEach, (uint32_t)(self + 0x2d4), 0x20, 8, 0x445230);
    CALL(Array_DestructEach, (uint32_t)(self + 0x40), 0xdc, 3, AT_TextSprite_Destruct);

    return CALL(ScreenObject_Destruct, self);
}
