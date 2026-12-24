#include "../decomp.h"

/* releases the reference counted buffer held at +0x04 and clears the three fields */
typedef struct RefHolder RefHolder;
struct RefHolder {
    uint32_t unknown_00; /* 0x00 */
    uint8_t *buf;        /* 0x04  two-byte header before data; buf[-1] is refcount */
    uint32_t field_08;   /* 0x08 */
    uint32_t field_0c;   /* 0x0c */
};
_Static_assert(offsetof(RefHolder, buf) == 4 && offsetof(RefHolder, field_08) == 8 &&
               offsetof(RefHolder, field_0c) == 0xc, "RefHolder");

GAME_FN(0x54cf20, THISCALL, void, RefHolder_Clear_54cf20, (RefHolder *self)) {
    uint8_t *p = self->buf;
    if (p != NULL) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 2));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    self->buf = NULL;
    self->field_08 = 0;
    self->field_0c = 0;
}
