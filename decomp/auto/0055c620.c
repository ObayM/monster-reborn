#include "../decomp.h"

typedef struct Unk55c620 Unk55c620;
struct Unk55c620 {
    uint8_t pad[0x14]; /* 0x00 */
    int32_t field_14;  /* 0x14 */
};
_Static_assert(offsetof(Unk55c620, field_14) == 0x14, "Unk55c620");

/* sets a field of the object to 4 */
GAME_FN(0x55c620, THISCALL, void, SceneStack_Return, (Unk55c620 *self)) {
    self->field_14 = 4;
}
