#include "../types/image_list.h"

/* moves ownership of a resource from one OwnedPtr to another, releasing the destination's old resource */
GAME_FN(0x40f0d0, THISCALL, OwnedPtr *, OwnedPtr_MoveAssign, (OwnedPtr *self, OwnedPtr *other)) {
    if (self != other) {
        void *old_ptr = self->ptr;
        if (old_ptr != other->ptr) {
            if (self->owns != 0 && old_ptr != NULL) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)old_ptr, old_ptr, 1);
            }
            self->owns = other->owns;
            other->owns = 0;
            self->ptr = other->ptr;
            return self;
        }
        self->owns = other->owns;
        other->owns = 0;
    }
    return self;
}
