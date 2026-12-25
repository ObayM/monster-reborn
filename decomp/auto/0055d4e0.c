#include "../decomp.h"

/* initializes a ListNode with a null object and no shared reference */
GAME_FN(0x55d4e0, THISCALL, uint32_t, SurfaceRef_ConstructEmpty, (uint32_t self)) {
    return CALL(SharedRef_ConstructLayer, self, 0, 0);
}
