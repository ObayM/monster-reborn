#include "../decomp.h"

/* dispatches to a handler based on the state at offset 0xd8 */
GAME_FN(0x5648d0, THISCALL, uint32_t, sub_5648d0, (void *self)) {
    uint32_t state = *(uint32_t *)((uint8_t *)self + 0xd8);
    switch (state) {
    case 1:
        return CALL_THIS(0x564900, self);
    case 2:
        return CALL_THIS(0x564af0, self);
    case 3:
        return CALL_THIS(0x564ce0, self);
    default:
        return 0;
    }
}
