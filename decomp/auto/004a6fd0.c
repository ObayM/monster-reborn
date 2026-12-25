#include "../decomp.h"

/* builds a shared-ref-wrapped RECT on the guest stack, links it into a temporary ref,
   registers it at this+0x3c, then releases the local ref */
typedef struct GuestSharedRef_4a6fd0 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} GuestSharedRef_4a6fd0;
_Static_assert(offsetof(GuestSharedRef_4a6fd0, vtbl) == 0 &&
               offsetof(GuestSharedRef_4a6fd0, obj) == 4 &&
               offsetof(GuestSharedRef_4a6fd0, next) == 8 &&
               offsetof(GuestSharedRef_4a6fd0, prev) == 0xc, "GuestSharedRef_4a6fd0");

GAME_FN(0x4a6fd0, THISCALL, void, RectList_AddExtra,
        (uint8_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile GuestSharedRef_4a6fd0 *A = (volatile GuestSharedRef_4a6fd0 *)(frame + 0x04);
    volatile GuestSharedRef_4a6fd0 *B = (volatile GuestSharedRef_4a6fd0 *)(frame - 0x10);
    uint32_t A_addr = (uint32_t)(uintptr_t)(frame + 0x04);
    uint32_t B_addr = (uint32_t)(uintptr_t)(frame - 0x10);
    uint32_t obj;

    obj = CALL(Mem_Alloc, 0x10);

    A->obj = obj;
    A->vtbl = ADDR(RectRef_Vtable);
    A->prev = A_addr;
    A->next = A_addr;

    WIN32(SetRect, obj, p1, p2, p3, p4);

    *(volatile uint32_t *)(frame + 0x30) = B_addr;
    B->vtbl = ADDR(RectRef_Vtable);

    if (A->next != 0) {
        B->next = A_addr;
        B->prev = A->prev;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)A->prev + 8) = B_addr;
        A->prev = B_addr;
    } else {
        B->next = 0;
        B->prev = 0;
    }

    B->obj = A->obj;

    CALL(Vector_PushRectRef, self + 0x3c, B->vtbl, B->obj, B->next, B->prev);

    {
        uint32_t next = A->next;
        A->vtbl = ADDR(RectRef_Vtable);
        if (next != 0) {
            if (next == A_addr) {
                CALL(Mem_Free, A->obj);
                return;
            }
            {
                uint32_t prev = A->prev;
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)next + 0xc) = prev;
                prev = A->prev;
                next = A->next;
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)prev + 8) = next;
            }
        }
    }
}
