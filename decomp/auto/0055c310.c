#include "../decomp.h"

/* sets the vtable pointer of an object under construction */
GAME_FN(0x55c310, THISCALL, void, Slide_Destruct, (void **self)) {
    *self = (void *)STR(0x5dc8e8, "`uT");
}
