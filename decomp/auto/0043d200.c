#include "../decomp.h"

/* destructor that resets several vtable pointers and releases refcounted globals */
GAME_FN(0x43d200, THISCALL, uint32_t, BanishedPile_Destruct, (uint8_t *self)) {
    uint32_t *obj;

    FIELD(uint32_t, self, 0x0) = ADDR(Pile_Vtable);
    Pile_PictureRefs = Pile_PictureRefs - 1;
    if (Pile_PictureRefs == 0) {
        obj = (uint32_t *)(uint32_t)Pile_Pictures;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            Pile_Pictures = (Layout *)(0);
        }
    }

    FIELD(uint32_t, self, 0x0) = ADDR(CardView_Vtable);
    CardView_Refs = CardView_Refs - 1;
    if (CardView_Refs == 0) {
        obj = (uint32_t *)CardView_BackPictures;
        if (obj != 0) {
            CALL(CardArt_Destruct, obj);
            CALL(Mem_Free, obj);
            CardView_BackPictures = 0;
        }

        obj = (uint32_t *)(uint32_t)CardView_Icons;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            CardView_Icons = (Layout *)(0);
        }
    }

    FIELD(uint32_t, self, 0xac) = ADDR(NumberFont_Vtable);
    NumberFont_Users = NumberFont_Users - 1;
    if (NumberFont_Users == 0) {
        obj = (uint32_t *)(uint32_t)NumberFont_Pictures;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }

    CALL(CardArt_Destruct, self + 0x54);
    return CALL(ScreenObject_Destruct, self);
}
