#include "../decomp.h"

GAME_FN(0x540d30, THISCALL, uint32_t, sub_540d30, (void *self)) {
    CALL(sub_540d40, self);
    return CALL(sub_540d60);
}
