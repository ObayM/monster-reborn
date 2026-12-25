#include "../types/asset_list.h"

/* releases an owned array (vector deleting with element size 0x10) and clears the pointer */
GAME_FN(0x549f90, THISCALL, void, NameArray_Free, (OwnedArray *self)) {
    uint8_t *p = self->data;
    if (p != NULL && self->owns != 0) {
        uint32_t count = *(uint32_t *)(p - 4);
        CALL(Array_DestructEach, p, 0x10, count, AT_RefString_Tidy);
        CALL(Mem_Free, p - 4);
        self->owns = 0;
    }
    self->data = NULL;
}
