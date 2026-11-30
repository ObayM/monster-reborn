#include "../decomp.h"

/* destructor: destroys member at +0x3cc, then runs the base cleanup on this */
GAME_FN(0x47b730, THISCALL, void, sub_47b730_47b730, (uint32_t self)) {
    CALL_THIS(0x4a9db0, self + 0x3cc);
    CALL_THIS(0x4597d0, self);
}
