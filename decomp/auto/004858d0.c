#include "../decomp.h"

/* initializes the object's members and vtables after releasing any previous refcounted buffer */
GAME_FN(0x4858d0, THISCALL, uint32_t, TutorialMenu_Destruct, (uint8_t *self))
{
    uint32_t p = FIELD(uint32_t, self, 0x224);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x224) = 0;
    FIELD(uint32_t, self, 0x228) = 0;
    FIELD(uint32_t, self, 0x22c) = 0;

    uint8_t *a = self + 0x16c;
    uint8_t *b = self + 0x194;
    CALL(String_Tidy, b + 0x7c, 1);
    FIELD(uint32_t, b, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), b, 0x7fffffff);
    CALL(OwnVec_DeleteAll, b + 0x5c);
    CALL(OwnVec_Clear, b + 0x5c);
    CALL(AssetList_Destruct, b);
    CALL(ScreenObject_Destruct, a);

    uint8_t *c = self + 0xa8;
    uint8_t *d = self + 0x14c;
    uint8_t *e = self + 0x150;
    FIELD(uint32_t, e, 0x00) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, e);
    FIELD(uint32_t, e, 0x00) = ADDR(SharedRef_BaseVtable);
    FIELD(uint32_t, d, 0x00) = ADDR(TextLayoutRef_BaseVtable);

    uint8_t *f = self + 0xc0;
    CALL(String_Tidy, f + 0x7c, 1);
    CALL(ImageList_Destruct, f);
    CALL(ScreenObject_Destruct, c);

    uint8_t *g = self + 0x1c;
    CALL(String_Tidy, g + 0x7c, 1);
    FIELD(uint32_t, g, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), g, 0x7fffffff);
    CALL(OwnVec_DeleteAll, g + 0x5c);
    CALL(OwnVec_Clear, g + 0x5c);
    uint32_t result = CALL(AssetList_Destruct, g);

    FIELD(uint32_t, self, 0x00) = ADDR(Screen_BaseVtable);
    return result;
}
