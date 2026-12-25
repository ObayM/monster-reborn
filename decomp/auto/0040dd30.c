#include "../types/image_list.h"

/* links a node onto the circular list whose sentinel lives at this+0x4c, sharing the sentinel's object */
GAME_FN(0x40dd30, THISCALL, uint32_t, ImageList_GetRef, (ImageList *self, SharedRef *node)) {
    SharedRef *head = &self->ref;
    node->vtbl = ADDR(ImageRef_Vtable);
    if (head->next != NULL) {
        node->next = head;
        node->prev = head->prev;
        head->prev->next = node;
        head->prev = node;
        node->obj = head->obj;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = head->obj;
    }
    return (uint32_t)node;
}
