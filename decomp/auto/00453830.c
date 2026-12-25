#include "../decomp.h"

/* constructor-like routine: runs base init, installs vtable, decodes a 16-bit
   descriptor from the given object and stores derived fields */
typedef struct CtorObj453830 CtorObj453830;
struct CtorObj453830 {
    void *vtbl;      /* 0x00 */
    uint32_t unk04;  /* 0x04 */
    uint32_t unk08;  /* 0x08 */
    uint32_t f0c;    /* 0x0c */
    uint32_t f10;    /* 0x10 */
    uint32_t unk14;  /* 0x14 */
    uint32_t lo18;   /* 0x18 */
    uint32_t hi1c;   /* 0x1c */
    uint32_t f20;    /* 0x20 */
};
_Static_assert(offsetof(CtorObj453830, vtbl) == 0x00 &&
               offsetof(CtorObj453830, f0c) == 0x0c &&
               offsetof(CtorObj453830, f10) == 0x10 &&
               offsetof(CtorObj453830, lo18) == 0x18 &&
               offsetof(CtorObj453830, hi1c) == 0x1c &&
               offsetof(CtorObj453830, f20) == 0x20,
               "CtorObj453830 layout");


GAME_FN(0x453830, THISCALL, CtorObj453830 *, CardFadeEffect_Construct,
        (CtorObj453830 *self, uint32_t arg)) {
    uint32_t p;
    uint32_t u;
    uint32_t a1, a2, a3;
    uint32_t f;
    uint64_t v;

    CALL(ScreenObject_Construct, (uint32_t)self, 1);

    self->f10 = 0;
    self->vtbl = (void *)ADDR(CardFadeEffect_Vtable);
    self->f20 = arg;

    p = CALL(CardView_GetSpot, arg, (uint16_t *)&arg);
    u = (uint32_t)*(uint16_t *)p;

    a3 = (u >> 6) & 0xff;
    a2 = (u >> 1) & 0x1f;
    a1 = u & 1;

    v = CALL64(Place_GetScreenPos, a1, a2, a3);
    f = (a3 << 4) + 0x201;

    self->lo18 = (uint32_t)v;
    self->f0c = f;
    self->hi1c = (uint32_t)(v >> 32);

    return self;
}
