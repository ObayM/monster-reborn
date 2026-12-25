#include "../types/std.h"

/* assigns the picture's shared ref (passed by value on the stack) to the cursor and repositions it */
GAME_FN(0x54b390, THISCALL, void, SoftCursor_SetPicture, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t x, uint32_t y)) {
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    SharedRef *held;

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 1;
    CALL(SoftCursor_SetActive, self, 1);

    held = (SharedRef *)(self + 0x14);
    if (held != ref) {
        VCALL(held, 4);
        if (ref->next != NULL) {
            held->next = ref;
            held->prev = ref->prev;
            ref->prev->next = held;
            ref->prev = held;
        }
        held->obj = ref->obj;
    }
    FIELD(uint32_t, self, 4) = x;
    FIELD(uint32_t, self, 8) = y;

    void *surface = FIELD(void *, self, 0x18);
    VCALL(surface, 0x38, self + 0x3c, self + 0x38);

    /* let go of the temporary that carried the ref in */
    ref->vtbl = ADDR(LayerRef_Vtable);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL)
                VCALL(ref->obj, 0, 1);
            return;
        }
        ref->next->prev = ref->prev;
        ref->prev->next = ref->next;
    }
}
