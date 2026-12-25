#include "../decomp.h"

/* calls one method on the object, then tail-calls another routine */
GAME_FN(0x4a9bf0, THISCALL, uint32_t, sub_4a9bf0, (uint32_t self)) {
    (void)CALL(sub_4a9c00, self);
    return CALL_THIS(AT_sub_4a9c20, self);
}
