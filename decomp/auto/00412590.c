#include "../types/std.h"

/* takes one shared pointer out of a vector: moves the later ones down and destroys the last */
GAME_FN(0x412590, THISCALL, SharedRef *, Vector_EraseGameScreen, (Vector *self, SharedRef *at))
{
    SharedRef *end = (SharedRef *)self->last;

    for (SharedRef *to = at, *from = at + 1; from != end; to++, from++) {
        VCALL(to, 4);
        if (from->next != NULL) {
            to->next = from;
            to->prev = from->prev;
            from->prev->next = to;
            from->prev = to;
        }
        to->obj = from->obj;
    }

    end = (SharedRef *)self->last;
    for (SharedRef *p = end - 1; p != end; p++) {
        VCALL(p, 0, 0);
    }

    self->last -= 0x10;
    return at;
}
