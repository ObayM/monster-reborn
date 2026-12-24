#include "../decomp.h"

/* releases the referenced object if requested, then clears the three pointer fields */
typedef struct RefHolder54d170 RefHolder54d170;
struct RefHolder54d170 {
    uint32_t field0;  /* 0x00 */
    void *ptr4;       /* 0x04 */
    uint32_t field8;  /* 0x08 */
    uint32_t fieldc;  /* 0x0c */
};
_Static_assert(offsetof(RefHolder54d170, ptr4) == 4 && offsetof(RefHolder54d170, field8) == 8 &&
               offsetof(RefHolder54d170, fieldc) == 0xc, "RefHolder54d170");

GAME_FN(0x54d170, THISCALL, void, RefHolder_Release_54d170, (RefHolder54d170 *self, uint8_t release)) {
    if (release != 0 && self->ptr4 != NULL) {
        uint32_t obj = (uint32_t)self->ptr4;
        uint8_t count = *(uint8_t *)(obj - 1);
        if (count == 0 || count == 0xff) {
            CALL_CDECL(0x54a2d0, obj - 2);
        } else {
            *(uint8_t *)(obj - 1) = (uint8_t)(count - 1);
        }
    }
    self->ptr4 = NULL;
    self->field8 = 0;
    self->fieldc = 0;
}
