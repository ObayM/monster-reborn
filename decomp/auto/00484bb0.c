#include "../pictures.h"

/* destructor: release refcounted buffer, destroy embedded vector and sub-objects */
GAME_FN(0x484bb0, THISCALL, uint32_t, TutorialBustUp_Destruct, (uint8_t *self)) {
    uint8_t *pictures = self + 0x28;    /* the bust up pictures' ImageList */
    uint32_t text = FIELD(uint32_t, self, 0xa8);    /* the layout's file name */
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t refcount = *users;
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(refcount - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, pictures, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint8_t *first = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60);
    uint8_t *last = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x64);
    for (uint8_t *picture = first; picture != last; picture += 8) {
        CALL(OwnedPtr_Delete, picture, 0);
    }
    FIELD(uint32_t, pictures, 0x64) = (uint32_t)(uintptr_t)first;
    uint8_t *leftover = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60);
    for (; leftover != first; leftover += 8) {
        CALL(OwnedPtr_Delete, leftover, 0);
    }
    uint8_t *array = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60);
    CALL(Mem_Free, array);
    FIELD(uint32_t, pictures, 0x60) = 0;
    FIELD(uint32_t, pictures, 0x64) = 0;
    FIELD(uint32_t, pictures, 0x68) = 0;
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
