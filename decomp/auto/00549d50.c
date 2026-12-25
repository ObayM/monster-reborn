#include "../decomp.h"

/* destructor: resets the vtable, releases the owned buffer and clears the fields */
typedef struct IntArray IntArray;
struct IntArray {
    uint32_t *vtbl;   /* 0x00 */
    uint32_t *data;   /* 0x04 */
    uint8_t owned;    /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(IntArray, data) == 4 && offsetof(IntArray, owned) == 8, "IntArray");

GAME_FN(0x549d50, THISCALL, uint32_t, IntArray_Destruct, (IntArray *self)) {
    uint32_t result = (uint32_t)self->data;
    self->vtbl = (uint32_t *)ADDR(IntArray_Vtable);
    if (result != 0 && self->owned != 0) {
        result = CALL(Mem_Free, result);
        self->owned = 0;
    }
    self->data = NULL;
    return result;
}
