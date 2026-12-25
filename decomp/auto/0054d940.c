#include "../types/surface.h"

/* A shared reference to a new surface holding a copy of this one. */
GAME_FN(0x54d940, THISCALL, uint32_t, Surface_CopyShared, (Surface *self, SharedRef *out)) {
    /* the original's frame: room for the copy's size, a flag and a reference that holds the copy */
    struct {
        uint32_t spare;     /* 0x00 */
        uint32_t height;    /* 0x04 */
        uint32_t width;     /* 0x08 */
        uint32_t ready;     /* 0x0c  the frame reference holds the copy */
        SharedRef holder;   /* 0x10 */
    } *frame = (void *)guest_frame();

    frame->ready = 0;
    frame->holder.obj = (Surface *)CALL(Surface_MakeNew);

    /* a reference of our own on the frame that holds the copy first, so a failure leaves nothing behind */
    frame->holder.vtbl = ADDR(LayerRef_Vtable);
    frame->holder.prev = &frame->holder;
    frame->holder.next = &frame->holder;

    /* the size of this surface, remembered for the new one */
    VCALL(self, SURFACE_GET_SIZE, &frame->width, &frame->height);

    Surface *copy = frame->holder.obj;
    VCALL(copy, SURFACE_CREATE_CLEARED, frame->width, frame->height, 0);

    copy = frame->holder.obj;
    VCALL(copy, SURFACE_DRAW, self, 0, 0, 0, 0, 0);

    SharedRef *next = frame->holder.next;
    out->vtbl = ADDR(LayerRef_Vtable);
    if (next) {
        out->next = &frame->holder;
        SharedRef *prev = frame->holder.prev;
        out->prev = prev;
        prev->next = out;
        next = frame->holder.next;
        frame->holder.prev = out;
    } else {
        out->next = NULL;
        out->prev = NULL;
    }

    copy = frame->holder.obj;
    frame->ready = 1;
    out->obj = copy;
    frame->holder.vtbl = ADDR(LayerRef_Vtable);

    /* the frame reference lets go again: out is what keeps the copy alive */
    if (next) {
        if (next == &frame->holder) {
            if (copy) {
                VCALL(copy, SURFACE_DELETE, 1);
            }
        } else {
            SharedRef *prev = frame->holder.prev;
            next->prev = prev;
            prev->next = frame->holder.next;
        }
    }
    return (uint32_t)out;
}
