#include "../decomp.h"

/* sets the vtable pointer of an object under construction */
GAME_FN(0x55c310, THISCALL, void, sub_55c310, (void **self)) {
    *self = (void *)STR(0x5dc8e8, "`uT");
}
