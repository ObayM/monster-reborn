#include "../decomp.h"

/* sets field 0x68 to field 0x6c plus the given delta */
typedef struct Obj_563130 Obj_563130;
struct Obj_563130 {
    uint8_t pad[0x68];      /* 0x00 */
    int32_t value;          /* 0x68 */
    int32_t base;           /* 0x6c */
};
_Static_assert(offsetof(Obj_563130, value) == 0x68 && offsetof(Obj_563130, base) == 0x6c, "Obj_563130");

GAME_FN(0x563130, THISCALL, uint32_t, TextStyle_SetPosition, (Obj_563130 *self, int32_t delta)) {
    int32_t v = self->base + delta;
    self->value = v;
    return (uint32_t)v;
}
