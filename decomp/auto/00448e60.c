#include "../types/std.h"

/* lets go of the referenced object: on an empty ring it destroys it, otherwise it just unlinks the node */
GAME_FN(0x448e60, THISCALL, void, SharedRef_DestructQuestionWindow, (SharedRef *self)) {
    self->vtbl = ADDR(QuestionWindowRef_Vtable);

    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                VCALL(self->obj, 0, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
