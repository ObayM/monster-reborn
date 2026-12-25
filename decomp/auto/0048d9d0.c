#include "../types/tutorial.h"

/* destroys the two embedded containers and then the base subobject */
GAME_FN(0x48d9d0, THISCALL, uint32_t, Chat_Destruct, (Chat *self)) {
    CALL(Array_DestructEach, &self->lines[0], 0x10, 2, AT_RefString_Tidy);
    CALL(Array_DestructEach, &self->balloons[0], 0xc4, 2, AT_Balloon_Destruct);
    return CALL(ScreenObject_Destruct, self);
}
