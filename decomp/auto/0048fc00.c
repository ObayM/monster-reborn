#include "../decomp.h"

/* sets the object's vtable pointer to 0x5dbe20 */
GAME_FN(0x48fc00, THISCALL, void, sub_48fc00, (void *self)) {
    FIELD(uint32_t, self, 0) = 0x5dbe20;
}
