#include "../decomp.h"

typedef struct Obj_493ce0 {
    uint32_t vtbl;   /* 0x00 */
    uint32_t p04;    /* 0x04 */
    uint32_t p08;    /* 0x08 */
    uint32_t p0c;    /* 0x0c */
    uint32_t p10;    /* 0x10 */
    uint32_t p14;    /* 0x14 */
    uint32_t p18;    /* 0x18 */
    uint32_t p1c;    /* 0x1c */
} Obj_493ce0;

_Static_assert(offsetof(Obj_493ce0, p04) == 0x04 &&
               offsetof(Obj_493ce0, p08) == 0x08 &&
               offsetof(Obj_493ce0, p0c) == 0x0c &&
               offsetof(Obj_493ce0, p14) == 0x14 &&
               offsetof(Obj_493ce0, p18) == 0x18 &&
               offsetof(Obj_493ce0, p1c) == 0x1c, "Obj_493ce0");

/* releases two reference-counted blocks and clears their pointers/fields */
GAME_FN(0x493ce0, THISCALL, void, sub_493ce0, (Obj_493ce0 *self)) {
    uint32_t p;
    uint8_t c;

    p = self->p14;
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    self->p14 = 0;
    self->p18 = 0;
    self->p1c = 0;

    p = self->p04;
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c != 0 && c != 0xff) {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            self->p04 = 0;
            self->p08 = 0;
            self->p0c = 0;
            return;
        }
        CALL_CDECL(0x54a2d0, p - 1);
    }
    self->p04 = 0;
    self->p08 = 0;
    self->p0c = 0;
}
