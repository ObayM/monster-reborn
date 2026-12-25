#include "../types/std.h"

/* assigns a shared-ref picture (passed by value on the stack) to the cursor and repositions it */
GAME_FN(0x54b390, THISCALL, void, SoftCursor_SetPicture, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t p5, uint32_t p6)) {
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    SharedRef *dst = (SharedRef *)(self + 0x14);

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 1;
    CALL(SoftCursor_SetActive, self, 1);

    if (dst != ref) {
        CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
        if (ref->next != NULL) {
            dst->next = ref;
            dst->prev = ref->prev;
            ref->prev->next = dst;
            ref->prev = dst;
        }
        dst->obj = ref->obj;
    }
    FIELD(uint32_t, self, 4) = p5;
    FIELD(uint32_t, self, 8) = p6;
    void *pic = FIELD(void *, self, 0x18);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, pic, 0))[0xe], pic, (uint32_t)(self + 0x3c), (uint32_t)(self + 0x38));

    ref->vtbl = ADDR(LayerRef_Vtable);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL)
                CALL_THIS(((uint32_t *)FIELD(uint32_t, ref->obj, 0))[0], ref->obj, 1);
            return;
        }
        ref->next->prev = ref->prev;
        ref->prev->next = ref->next;
    }
}
