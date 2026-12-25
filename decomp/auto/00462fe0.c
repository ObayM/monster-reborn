#include "../types/screen_object.h"

/* erases every ref in the vector whose object reports it is no longer active, keeping the shared rings linked */
GAME_FN(0x462fe0, THISCALL, void, DeckTable_RemoveArrived, (Vector *refs)) {
    SharedRef *cur = (SharedRef *)refs->first;
    if (cur == (SharedRef *)refs->last) {
        return;
    }
    SharedRef *ahead = cur + 1;
    do {
        ScreenObject *obj = (ScreenObject *)cur->obj;
        if ((VCALL(obj, SCREEN_OBJECT_IS_ACTIVE) & 0xff) != 0) {
            cur++;
            ahead++;
            continue;
        }
        SharedRef *end = (SharedRef *)refs->last;
        if (ahead != end) {
            for (SharedRef *src = ahead; src != end; src++) {
                SharedRef *dest = src - 1;
                /* let go of the ref being overwritten, then take over src's place in its object's ring */
                VCALL(dest, 4);
                if (src->next) {
                    dest->next = src;
                    dest->prev = src->prev;
                    src->prev->next = dest;
                    src->prev = dest;
                }
                dest->obj = src->obj;
            }
        }
        /* the copy left over at the end is destroyed and the vector shrinks by one */
        SharedRef *spare = (SharedRef *)refs->last - 1;
        VCALL(spare, 0, 0);
        refs->last -= 0x10;
    } while (cur != (SharedRef *)refs->last);
}
