#include "../decomp.h"

/* appends an owning pointer (owned flag, pointer) passed by value; the append takes it over and clears the flag, otherwise it's freed */
GAME_FN(0x45b990, THISCALL, void, sub_45b990_45b990, (uint32_t self, uint32_t flag, uint32_t arg)) {
    uint32_t *owner = STACK_ARGS(uint32_t, 0);
    CALL_THIS(0x45bdf0, self, FIELD(uint32_t, self, 8), 1, owner);
    if ((uint8_t)owner[0] != 0) {
        CALL_CDECL(0x54a2d0, owner[1]);
    }
}
