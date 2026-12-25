#include "../decomp.h"

/* destructor of a large object: tears down embedded members, then the 0x10-byte element vector at +4 */
static void Rel3020_44c9a0(void) {
    GAME_VAR(int32_t, ADDR(Pile_PictureRefs)) = GAME_VAR(int32_t, ADDR(Pile_PictureRefs)) - 1;
    if (GAME_VAR(int32_t, ADDR(Pile_PictureRefs)) == 0) {
        uint32_t obj = (uint32_t)Pile_Pictures;
        if (obj != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x34), obj, 1);
            Pile_Pictures = (Layout *)(0);
        }
    }
}

static void Rel2fd0_44c9a0(void) {
    GAME_VAR(int32_t, ADDR(CardView_Refs)) = GAME_VAR(int32_t, ADDR(CardView_Refs)) - 1;
    if (GAME_VAR(int32_t, ADDR(CardView_Refs)) == 0) {
        uint32_t a = CardView_BackPictures;
        if (a != 0) {
            CALL(CardPictures_Delete, a, 1);
            CardView_BackPictures = 0;
        }
        uint32_t obj = (uint32_t)CardView_Icons;
        if (obj != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x34), obj, 1);
            CardView_Icons = (Layout *)(0);
        }
    }
}

static void Member_44c9a0(uint8_t *p) {
    FIELD(uint32_t, p, 0) = ADDR(Pile_Vtable);
    Rel3020_44c9a0();
    FIELD(uint32_t, p, 0) = ADDR(CardView_Vtable);
    Rel2fd0_44c9a0();
    CALL(NumberFont_Destruct, p + 0xac);
    CALL(CardArt_Destruct, p + 0x54);
    CALL(ScreenObject_Destruct, p);
}

GAME_FN(0x44c9a0, THISCALL, void, SideViews_Destruct, (uint8_t *self)) {
    uint8_t *p;

    p = self + 0x3a0;
    FIELD(uint32_t, p, 0) = ADDR(Pile_Vtable);
    Rel3020_44c9a0();
    CALL(CardView_Destruct, p);

    p = self + 0x2e0;
    Member_44c9a0(p);

    p = self + 0x220;
    Member_44c9a0(p);

    p = self + 0x160;
    FIELD(uint32_t, p, 0) = ADDR(Pile_Vtable);
    Rel3020_44c9a0();
    CALL(CardView_Destruct, p);

    CALL(Array_DestructEach, self + 0x110, 0x10, 5, AT_SharedRef_DestructCardView);
    CALL(Array_DestructEach, self + 0x10, 0x10, 0x10, AT_SharedRef_DestructCardView);

    {
        uint8_t *end = FIELD(uint8_t *, self, 8);
        uint8_t *cur = FIELD(uint8_t *, self, 4);
        while (cur != end) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, cur, 0), 0), cur, 0);
            cur += 0x10;
        }
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
