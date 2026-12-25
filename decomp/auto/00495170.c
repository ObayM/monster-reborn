#include "../types/image_list.h"

/* if flagged active and holding an object, call its virtual disposing method (vtable+0x2c) with 1 */
GAME_FN(0x495170, THISCALL, void, OwnedPtr_DeleteMusic, (OwnedPtr *self)) {
    if (self->owns != 0 && self->ptr != NULL) {
        void *obj = self->ptr;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x2c), obj, 1);
    }
}
