#include "../types/asset_list.h"
#include "../types/screen_effect.h"

/* destructor: frees the canvas, releases the layout's name and its picture list, then the card art and the base */
GAME_FN(0x44ffa0, THISCALL, uint32_t, SpSummonEffect_Destruct, (SpSummonEffect *self)) {
    OwnedPtr *item;

    CALL(Surface_Destruct, &self->canvas);

    char *text = self->pictures.name.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint8_t *)(text - 1));
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    /* the original also has a first loop of OwnedPtr_MoveAssign calls before this one: cmp edi,edi
       always sets ZF, so it never runs */
    OwnedPtr *first = (OwnedPtr *)self->pictures.list.images.first;
    OwnedPtr *end = (OwnedPtr *)self->pictures.list.images.last;
    for (item = first; item != end; item++) {
        CALL(OwnedPtr_Delete, item, 0);
    }
    self->pictures.list.images.last = (uint8_t *)first;
    for (item = (OwnedPtr *)self->pictures.list.images.first; item != first; item++)
        CALL(OwnedPtr_Delete, item, 0);
    CALL(Mem_Free, self->pictures.list.images.first);
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;

    CALL(AssetList_Destruct, (AssetList *)&self->pictures.list);
    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}
