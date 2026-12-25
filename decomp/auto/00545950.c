#include "../decomp.h"

/* calls one helper with the incoming this pointer, then tail-calls another */
GAME_FN(0x545950, THISCALL, uint32_t, sub_545950, (uint32_t self)) {
    CALL(sub_545960, self);
    return CALL_THIS(AT_sub_545980, self);
}
