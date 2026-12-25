#include "../decomp.h"

/* destructor: resets the vtable, releases the owned buffer and clears the fields */
typedef struct EntryArray EntryArray;
struct EntryArray {
    uint32_t *vtbl;   /* 0x00 */
    void *data;       /* 0x04 */
    uint8_t owned;    /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(EntryArray, data) == 4 && offsetof(EntryArray, owned) == 8, "EntryArray");

GAME_FN(0x549d80, THISCALL, void, EntryArray_Destruct, (EntryArray *self)) {
    void *data = self->data;
    self->vtbl = (uint32_t *)ADDR(EntryArray_Vtable);
    if (data != NULL && self->owned != 0) {
        CALL(Mem_Free, data);
        self->owned = 0;
    }
    self->data = NULL;
}
