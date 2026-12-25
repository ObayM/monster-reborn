#include "../decomp.h"

/* initializes two embedded containers and then a base subobject */
GAME_FN(0x48d9d0, THISCALL, uint32_t, Chat_Destruct, (uint32_t self)) {
    CALL(Array_DestructEach, self + 0x198, 0x10, 2, AT_RefString_Tidy);
    CALL(Array_DestructEach, self + 0x10, 0xc4, 2, AT_Balloon_Destruct);
    return CALL(ScreenObject_Destruct, self);
}
