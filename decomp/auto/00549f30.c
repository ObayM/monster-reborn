#include "../types/asset_list.h"

/* move-assign for an owning array: frees the old array (with element destructor loop) and takes ownership from source */
GAME_FN(0x549f30, THISCALL, OwnedArray *, NameArray_Take, (OwnedArray *self, OwnedArray *src)) {
    if (self != src) {
        uint8_t *old = self->data;
        if (old != NULL && self->owns != 0) {
            uint32_t count = *(uint32_t *)(old - 4);
            CALL(Array_DestructEach, old, 0x10, count, AT_RefString_Tidy);
            CALL(Mem_Free, old - 4);
            self->owns = 0;
        }
        self->data = NULL;
        self->data = src->data;
        self->owns = src->owns;
        src->owns = 0;
    }
    return self;
}
