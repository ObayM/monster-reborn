#include "../decomp.h"

/* checks two predicates, then resets a subsystem through a helper object and reports success */
typedef struct Sub494a60 Sub494a60;
struct Sub494a60 {
    void **vtbl;          /* 0x00 */
    uint32_t pad04;       /* 0x04 */
    void **obj;           /* 0x08  helper object whose first dword is its vtable */
    uint8_t pad0c[0x28];  /* 0x0c */
    uint8_t f34;          /* 0x34 */
    uint8_t f35;          /* 0x35 */
    uint32_t f38;         /* 0x38 */
    uint32_t f3c;         /* 0x3c */
};
_Static_assert(offsetof(Sub494a60, obj) == 0x08 && offsetof(Sub494a60, f34) == 0x34 &&
               offsetof(Sub494a60, f35) == 0x35 && offsetof(Sub494a60, f38) == 0x38 &&
               offsetof(Sub494a60, f3c) == 0x3c, "Sub494a60");

GAME_FN(0x494a60, FASTCALL, uint32_t, MusicPlayer_Resume, (Sub494a60 *self, uint32_t arg)) {
    if ((uint8_t)CALL_FAST(self->vtbl[7], self, arg) != 0) {
        return 0x63;
    }
    if ((uint8_t)CALL_THIS(self->vtbl[0x11], self) == 0) {
        return 0x63;
    }

    CALL_THIS(((void **)*self->obj)[2], self->obj, 0);
    CALL_THIS(((void **)*self->obj)[0xf], self->obj, self->f38);

    {
        uint32_t r = CALL_THIS(((void **)*self->obj)[1], self->obj);
        uint32_t v3c = self->f3c;
        self->f34 = (uint8_t)r;
        CALL_THIS(((void **)*self->obj)[8], self->obj, v3c);
    }

    {
        uint8_t cl = self->f34;
        uint32_t eax = 0;
        self->f35 = 0;
        self->f38 = 0;
        if (cl == 0) eax = 1;
        return eax;
    }
}
