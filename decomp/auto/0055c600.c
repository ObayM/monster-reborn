#include "../decomp.h"

/* sets a state/type field to 3 and stores the argument in the adjacent field */
typedef struct Obj_55c600 Obj_55c600;
struct Obj_55c600 {
    uint8_t pad[0x14];   /* 0x00 */
    uint32_t state;      /* 0x14 */
    uint32_t value;      /* 0x18 */
};
_Static_assert(offsetof(Obj_55c600, state) == 0x14 && offsetof(Obj_55c600, value) == 0x18, "Obj_55c600");

GAME_FN(0x55c600, THISCALL, uint32_t, Obj_SetState_55c600, (Obj_55c600 *self, uint32_t value)) {
    self->state = 3;
    self->value = value;
    return value;
}
