#include "../types/image_list.h"

/* drops the object of an auto_ptr: clears the owner flag and the pointer, deleting the object through vtable entry 0 if it was owned */
GAME_FN(0x481e90, THISCALL, void, AutoPtr_Reset, (OwnedPtr *self)) {
    uint8_t owns = self->owns;
    self->owns = 0;
    if (owns == 0) {
        self->ptr = NULL;
    } else {
        void *obj = self->ptr;
        self->ptr = NULL;
        if (obj != NULL) {
            CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
        }
    }
}
