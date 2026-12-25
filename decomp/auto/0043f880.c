#include "../types/card_info.h"

/* Holds a reference to the default text style. */
GAME_FN(0x43f880, THISCALL, TextLayoutRef *, TextStyle_ConstructHolder, (TextLayoutRef *self))
{
    SharedRef *layout = &self->layout;

    layout->obj = NULL;
    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    layout->prev = NULL;
    layout->next = NULL;
    self->vtbl = ADDR(TextLayoutRef_Vtable);

    volatile SharedRef made = {0, NULL, NULL, NULL};
    void *factory = (void *)TextLayout_Factory;
    SharedRef *source = (SharedRef *)VCALL(factory, 0x04, (SharedRef *)&made);

    if (layout != source) {
        VCALL(layout, 0x04);
        if (source->next) {
            layout->next = source;
            layout->prev = source->prev;
            source->prev->next = layout;
            source->prev = layout;
        }
        layout->obj = source->obj;
    }

    made.vtbl = ADDR(SharedRef_TextLayoutVtable);
    SharedRef *next = made.next;
    if (next) {
        if (next == (SharedRef *)&made) {
            void *obj = made.obj;
            if (obj) {
                VCALL(obj, 0x00, 1);
            }
        } else {
            next->prev = made.prev;
            SharedRef *prev = made.prev;
            prev->next = made.next;
        }
    }

    return self;
}
