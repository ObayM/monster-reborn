#include "../types/std.h"

/* lets go of its own object, then shares the other's */
GAME_FN(0x4433f0, THISCALL, SharedRef *, SharedRef_Assign, (SharedRef *self, SharedRef *other)) {
    if (self != other) {
        VCALL(self, 4);
        if (other->next) {
            self->next = other;
            self->prev = other->prev;
            other->prev->next = self;
            other->prev = self;
        }
        self->obj = other->obj;
    }
    return self;
}
