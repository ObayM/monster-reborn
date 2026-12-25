#include "../types/std.h"

/* the string destructor: releases the shared text buffer and clears the fields */
GAME_FN(0x55dc70, THISCALL, void, RefString_Tidy, (String *self)) {
    String_Free(self);
}
