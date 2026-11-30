#include "../decomp.h"

typedef struct ObjA ObjA;
struct ObjA {
    void **vtbl;    /* 0x00 */
    char pad04[0x0c];
    uint8_t *flags; /* 0x10 */
    char pad14[0x08];
    int32_t *vals;  /* 0x1c */
    char pad20[0x08];
    int32_t *aux;   /* 0x28 */
};
_Static_assert(offsetof(ObjA, flags) == 0x10 && offsetof(ObjA, vals) == 0x1c && offsetof(ObjA, aux) == 0x28, "ObjA");

/* sets slot value (if not -1), then marks slot active and calls virtual method 0x40 once */
GAME_FN(0x549ba0, THISCALL, uint32_t, sub_549ba0, (ObjA *self, int32_t idx, int32_t val)) {
    if (val != -1) {
        self->vals[idx] = val;
        self->aux[idx] = 0;
    }
    if (self->flags[idx] != 0) {
        return 0;
    }
    self->flags[idx] = 1;
    return CALL_THIS(((uint32_t *)self->vtbl)[0x10], self, idx);
}
