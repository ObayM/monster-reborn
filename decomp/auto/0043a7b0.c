#include "../types/duel_list.h"

static void release_string(String *s) {
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

static void leave_ring(SharedRef *ref) {
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj)
                VCALL(ref->obj, 0x24, 1);
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
}

/* drops the pictures and lets go of the mouse */
GAME_FN(0x43a7b0, THISCALL, void, ScrollBar_Destruct, (ScrollBar *self)) {
    Layout *pictures = &self->pictures;
    release_string(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&pictures->list, 0x14, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    self->control.vtbl = ADDR(Control_Vtable);
    SharedRef *mouse = &self->control.game;
    mouse->vtbl = ADDR(MouseRef_Vtable);
    leave_ring(mouse);
    mouse->vtbl = ADDR(BaseRef_Vtable);
}
