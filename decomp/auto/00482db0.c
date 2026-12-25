#include "../decomp.h"

/* releases a refcounted buffer pointed to at +0x08, then clears three fields */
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
    uint8_t *p = self->data;
    if (p != NULL) {
        uint8_t *ref = p - 1;
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    self->data = NULL;
    self->field_0c = 0;
    self->field_10 = 0;
}
