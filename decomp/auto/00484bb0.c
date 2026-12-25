#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/tutorial.h"

/* destructor: release the layout's file name, empty the picture list and destroy the screen object */
GAME_FN(0x484bb0, THISCALL, uint32_t, TutorialBustUp_Destruct, (TutorialBustUp *self)) {
    Layout *pictures = &self->pictures;
    String *name = &pictures->name;
    uint32_t text = (uint32_t)(uintptr_t)name->text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t refcount = *users;
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(refcount - 1);
        }
    }
    name->text = 0;
    name->length = 0;
    name->room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* slot 0x14: give back every picture the list still holds */
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);

    Vector *images = &pictures->list.images;
    uint8_t *first = (uint8_t *)(uintptr_t)images->first;
    uint8_t *last = (uint8_t *)(uintptr_t)images->last;
    for (uint8_t *picture = first; picture != last; picture += 8) {
        CALL(OwnedPtr_Delete, picture, 0);
    }
    images->last = (uint8_t *)(uintptr_t)first;
    uint8_t *leftover = (uint8_t *)(uintptr_t)images->first;
    for (; leftover != first; leftover += 8) {
        CALL(OwnedPtr_Delete, leftover, 0);
    }
    uint8_t *array = (uint8_t *)(uintptr_t)images->first;
    CALL(Mem_Free, array);
    images->first = 0;
    images->last = 0;
    images->end = 0;
    CALL(AssetList_Destruct, (AssetList *)pictures);
    return CALL(ScreenObject_Destruct, self);
}
