#include "../types/button.h"

/* moves the shared reference passed by value (the four arguments) into the button's input, then destroys it */
GAME_FN(0x447ad0, THISCALL, void, Button_SetInput,
        (Button *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    SharedRef *input = &self->input;
    SharedRef *next;
    void *obj;

    VCALL(self, 0x28);

    if (input != ref) {
        VCALL(input, 0x04);
        next = ref->next;
        if (next) {
            input->next = ref;
            SharedRef *prev = ref->prev;
            input->prev = prev;
            prev->next = input;
            next = ref->next;
            ref->prev = input;
        }
        obj = ref->obj;
        input->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }

    ref->vtbl = ADDR(InputRef_Vtable);
    if (!next) {
        return;
    }
    if (next == ref) {
        if (obj) {
            VCALL(obj, 0x24, 1);
        }
        return;
    }
    next->prev = ref->prev;
    ref->prev->next = ref->next;
}
