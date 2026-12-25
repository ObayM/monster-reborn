#include "../decomp.h"

typedef struct Target Target;
struct Target {
    uint8_t pad0[0x44];   /* 0x00 */
    uint32_t field44;     /* 0x44 */
    char buf[0x103];      /* 0x48 */
    uint8_t field14b;     /* 0x14b */
};
_Static_assert(offsetof(Target, field44) == 0x44 && offsetof(Target, buf) == 0x48 &&
               offsetof(Target, field14b) == 0x14b, "Target");

typedef struct SelfVtbl SelfVtbl;
struct SelfVtbl {
    uint32_t m0;          /* 0x00 */
    uint32_t m4;          /* 0x04 */
};

typedef struct Self Self;
struct Self {
    uint8_t pad0[8];      /* 0x00 */
    void *vtbl;           /* 0x08  vtable ptr of embedded interface object at this+8 */
    Target *target;       /* 0x0c */
    uint8_t pad1[0x31];   /* 0x10 */
    uint8_t flag41;       /* 0x41 */
};
_Static_assert(offsetof(Self, vtbl) == 8 && offsetof(Self, target) == 0xc &&
               offsetof(Self, flag41) == 0x41, "Self");

/* copies a 0x103-byte name/buffer into the attached target, sets its id, then notifies */
GAME_FN(0x443790, THISCALL, uint32_t, NetPeer_Host, (Self *self, uint32_t arg1, uint32_t arg2)) {
    if (self->target == NULL)
        return 0x80004005u;
    self->flag41 = 1;
    Target *t = self->target;
    CALL(Multibyte_CopyN, t->buf, arg1, 0x103u);
    t->field14b = 0;
    self->target->field44 = arg2;
    int32_t res = (int32_t)CALL(Session_Host, self->target);
    if (res >= 0) {
        SelfVtbl *vt = (SelfVtbl *)self->vtbl;
        CALL_THIS(vt->m4, (uint8_t *)self + 8);
    }
    return (uint32_t)res;
}
