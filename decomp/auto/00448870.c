#include "../types/duel_list.h"

/* ScrollBar destructor: frees the layout's name, tears down the picture list, clears the image
 * array, restores the base vtables and unlinks the shared mouse reference */
GAME_FN(0x448870, THISCALL, void, ScrollBar_DestructBase, (ScrollBar *self)) {
    char *text = self->pictures.name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    ImageList *list = &self->pictures.list;
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    Vector *images = &list->images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, list);

    self->control.vtbl = ADDR(Control_Vtable);
    self->control.game.vtbl = ADDR(MouseRef_Vtable);

    SharedRef *shared = &self->control.game;
    if (shared->next != NULL) {
        if (shared->next == shared) {
            /* the last reference: let the object delete itself */
            if (shared->obj != NULL) {
                uint32_t *vtable = *(uint32_t **)shared->obj;
                CALL_THIS(vtable[9], shared->obj, 1);
            }
        } else {
            shared->next->prev = shared->prev;
            shared->prev->next = shared->next;
        }
        shared->prev = NULL;
        shared->next = NULL;
    }
    shared->obj = NULL;
    shared->vtbl = ADDR(BaseRef_Vtable);
}
