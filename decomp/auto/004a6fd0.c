#include "../types/rect_list.h"

/* builds a shared-ref-wrapped RECT on the guest stack, links it into a temporary ref,
   registers it at this->rects, then releases the local ref */
typedef struct GuestSharedRef_4a6fd0 {
    volatile uint32_t vtbl; /* 0x00 */
    volatile uint32_t obj;  /* 0x04 */
    volatile uint32_t next; /* 0x08 */
    volatile uint32_t prev; /* 0x0c */
} GuestSharedRef_4a6fd0;
_Static_assert(offsetof(GuestSharedRef_4a6fd0, vtbl) == 0 &&
               offsetof(GuestSharedRef_4a6fd0, obj) == 4 &&
               offsetof(GuestSharedRef_4a6fd0, next) == 8 &&
               offsetof(GuestSharedRef_4a6fd0, prev) == 0xc, "GuestSharedRef_4a6fd0");

GAME_FN(0x4a6fd0, THISCALL, void, RectList_AddExtra,
        (RectList *self, uint32_t left, uint32_t top, uint32_t right, uint32_t bottom))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile GuestSharedRef_4a6fd0 *holder = (volatile GuestSharedRef_4a6fd0 *)(frame + 0x04);
    volatile GuestSharedRef_4a6fd0 *ref = (volatile GuestSharedRef_4a6fd0 *)(frame - 0x10);
    uint32_t holder_addr = (uint32_t)(uintptr_t)holder;
    uint32_t ref_addr = (uint32_t)(uintptr_t)ref;

    uint32_t rect = CALL(Mem_Alloc, 0x10);
    holder->obj = rect;
    holder->vtbl = ADDR(RectRef_Vtable);
    holder->prev = holder_addr;
    holder->next = holder_addr;

    WIN32(SetRect, rect, left, top, right, bottom);

    *(volatile uint32_t *)(frame + 0x30) = ref_addr;
    ref->vtbl = ADDR(RectRef_Vtable);

    if (holder->next != 0) {
        ref->next = holder_addr;
        ref->prev = holder->prev;
        ((volatile GuestSharedRef_4a6fd0 *)holder->prev)->next = ref_addr;
        holder->prev = ref_addr;
    } else {
        ref->next = 0;
        ref->prev = 0;
    }

    ref->obj = holder->obj;

    CALL(Vector_PushRectRef, &self->rects, ref->vtbl, ref->obj, ref->next, ref->prev);

    /* let go of the temporary ref around the holder */
    uint32_t next = holder->next;
    holder->vtbl = ADDR(RectRef_Vtable);
    if (next == 0)
        return;
    if (next == holder_addr) {
        CALL(Mem_Free, holder->obj);
        return;
    }
    uint32_t prev = holder->prev;
    ((volatile GuestSharedRef_4a6fd0 *)next)->prev = prev;
    prev = holder->prev;
    next = holder->next;
    ((volatile GuestSharedRef_4a6fd0 *)prev)->next = next;
}
