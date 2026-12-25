#include "../decomp.h"

/* destructor: resets vtable, optionally destroys and frees a vector buffer, clears fields */
typedef struct VecHolder VecHolder;
struct VecHolder {
    void *vtbl;      /* 0x00 */
    void *data;      /* 0x04  allocated buffer (real start is data-4) */
    uint8_t owned;   /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(VecHolder, data) == 4 && offsetof(VecHolder, owned) == 8, "VecHolder");

GAME_FN(0x549db0, THISCALL, void, VecHolder_Destroy, (VecHolder *self)) {
    uint32_t data = (uint32_t)self->data;
    self->vtbl = (void *)0x5dca48;
    if (data != 0 && self->owned != 0) {
        if (data != 0) {
            uint32_t count = FIELD(uint32_t, (void *)(data - 4), 0);
            uint32_t base = data - 4;
            CALL(VectorDtorIterator_5c3c2d, data, 0x10, count, AT_RefStr_Release);
            CALL(sub_54a2d0, base);
        }
        self->owned = 0;
    }
    self->data = NULL;
}
