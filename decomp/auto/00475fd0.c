#include "../types/deck_windows.h"

/* removes every window that has finished closing (state 4) from the stack's vector of windows, closing up the gap */
GAME_FN(0x475fd0, THISCALL, void, WindowStack_RemoveClosed, (WindowStack *self)) {
    SharedRef *cur = (SharedRef *)self->windows.first;
    if (cur == (SharedRef *)self->windows.last) return;
    do {
        if (((Panel *)cur->obj)->state == PANEL_CLOSED) {
            SharedRef *last = (SharedRef *)self->windows.last;
            SharedRef *src = cur + 1;
            if (src != last) {
                do {
                    SharedRef *dst = src - 1;
                    VCALL(dst, 0x04);
                    if (src->next != NULL) {
                        dst->next = src;
                        dst->prev = src->prev;
                        src->prev->next = dst;
                        src->prev = dst;
                    }
                    dst->obj = src->obj;
                    src++;
                } while (src != last);
            }
            last = (SharedRef *)self->windows.last;
            /* the slot that became surplus holds a duplicate now, destroy its ref */
            for (SharedRef *ref = last - 1; ref != last; ref++)
                VCALL(ref, 0x00, 0);
            self->windows.last -= sizeof(SharedRef);
        } else {
            cur++;
        }
    } while (cur != (SharedRef *)self->windows.last);
}
