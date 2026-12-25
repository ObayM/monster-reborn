#include "../types/place_marks.h"

/* deactivates every mark in the list */
GAME_FN(0x487e20, THISCALL, void, PlaceMarks_HideAll, (PlaceMarks *self)) {
    SharedRef *mark = (SharedRef *)self->marks.first;
    if (mark != (SharedRef *)self->marks.last) {
        do {
            ScreenObject *obj = (ScreenObject *)mark->obj;
            mark++;
            obj->active = 0;
        } while (mark != (SharedRef *)self->marks.last);
    }
}
