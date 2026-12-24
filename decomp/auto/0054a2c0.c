#include "../decomp.h"

/* forwards to a thiscall method on the global object at 0xa4ee38 (tail jump) */
GAME_FN(0x54a2c0, CDECLCALL, void, sub_54a2c0, (void)) {
    CALL_THIS(0x496650, (void *)0xa4ee38);
}
