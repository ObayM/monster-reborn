#include "../types/image_list.h"
#include "../types/screen_object.h"

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Name(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* the pictures vector's clear() and destructor as they were written out here */
static void Pictures_Free(Vector *images) {
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    for (uint8_t *image = first; image != last; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    images->last = first;

    /* the destructor runs over what is left, which is nothing */
    for (uint8_t *image = images->first; image != first; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

/* frees the duel end banner's pictures, then the screen object */
GAME_FN(0x483c80, THISCALL, uint32_t, DuelEndBanner_Destruct, (ScreenObject *self)) {
    Layout *pictures = (Layout *)((uint8_t *)self + 0x18);

    Release_Name((uint32_t)pictures->name.text);
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);
    Pictures_Free(&pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
