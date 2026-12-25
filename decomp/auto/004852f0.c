#include "../decomp.h"

/* destructor: destroys the member array at +0x104, releases the refcounted buffer at +0x90, then runs the base-class destructors */
GAME_FN(0x4852f0, THISCALL, uint32_t, JankenScreen_Destruct, (uint8_t *self)) {
    uint8_t *layout = self + 0x10;
    uint8_t *name;
    uint32_t result;
    CALL(Array_DestructEach, (uint32_t)(self + 0x104), 0xdc, 2, AT_TextSprite_Destruct);
    name = FIELD(uint8_t *, self, 0x90);
    if (name != NULL) {
        uint8_t users = name[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(name - 1));
        } else {
            name[-1] = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, layout, 0x80) = 0;
    FIELD(uint32_t, layout, 0x84) = 0;
    FIELD(uint32_t, layout, 0x88) = 0;
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);
    {
        uint32_t first = FIELD(uint32_t, layout, 0x60);
        uint32_t last = FIELD(uint32_t, layout, 0x64);
        CALL(OwnVec_Erase, layout + 0x5c, first, last);
    }
    CALL(OwnVec_Clear, layout + 0x5c);
    result = CALL(AssetList_Destruct, layout);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
    return result;
}
