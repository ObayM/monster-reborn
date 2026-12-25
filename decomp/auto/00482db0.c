#include "../types/std.h"

typedef struct Holder Holder;
struct Holder {
    uint32_t field_00;   /* 0x00 */
    uint32_t field_04;   /* 0x04 */
    uint8_t *data;       /* 0x08  points just past a refcount byte at data[-1] */
    uint32_t field_0c;   /* 0x0c */
    uint32_t field_10;   /* 0x10 */
};
_Static_assert(offsetof(Holder, data) == 8 && offsetof(Holder, field_0c) == 0xc &&
               offsetof(Holder, field_10) == 0x10, "Holder");

/* Frees the string kept after the first word. */
GAME_FN(0x482db0, THISCALL, void, NamedEntry_Destruct, (Holder *self)) {
    Text_Release(self->data);
    self->data = NULL;
    self->field_0c = 0;
    self->field_10 = 0;
}
