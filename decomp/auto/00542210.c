#include "../decomp.h"

/* returns an offset/pointer value, biased by 4 when a flag byte is set */
typedef struct Obj_542210 {
    uint8_t pad0[0x0c];
    int32_t value;      /* 0x0c */
    uint8_t pad1[0x14];
    uint8_t flag;       /* 0x24 */
} Obj_542210;
_Static_assert(offsetof(Obj_542210, value) == 0x0c && offsetof(Obj_542210, flag) == 0x24, "Obj_542210");

GAME_FN(0x542210, THISCALL, int32_t, Obj_GetValue_542210, (Obj_542210 *self)) {
    int32_t v = self->value;
    if (self->flag != 0) {
        v -= 4;
    }
    return v;
}
