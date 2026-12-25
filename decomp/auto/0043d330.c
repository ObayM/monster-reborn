#include "../decomp.h"

/* resets three global object registries and destroys this object's embedded subobjects */
GAME_FN(0x43d330, THISCALL, uint32_t, Pile_Destruct, (uint32_t *self)) {
    uint32_t v;
    uint32_t obj;
    uint32_t *pObj;

    self[0] = ADDR(Pile_Vtable);
    v = Pile_PictureRefs - 1;
    Pile_PictureRefs = v;
    if (v == 0) {
        obj = (uint32_t)Pile_Pictures;
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            Pile_Pictures = (Layout *)(0);
        }
    }

    self[0] = ADDR(CardView_Vtable);
    v = CardView_Refs - 1;
    CardView_Refs = v;
    if (v == 0) {
        obj = CardView_BackPictures;
        if (obj != 0) {
            CALL(CardArt_Destruct, (uint32_t *)obj);
            CALL(Mem_Free, obj);
            CardView_BackPictures = 0;
        }
        obj = (uint32_t)CardView_Icons;
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            CardView_Icons = (Layout *)(0);
        }
    }

    self[0xac / 4] = ADDR(NumberFont_Vtable);
    v = NumberFont_Users - 1;
    NumberFont_Users = v;
    if (v == 0) {
        obj = (uint32_t)NumberFont_Pictures;
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }

    CALL(CardArt_Destruct, (uint32_t *)((uint8_t *)self + 0x54));
    return CALL(ScreenObject_Destruct, self);
}
