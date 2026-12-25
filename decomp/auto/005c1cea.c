#include "../decomp.h"

/* constructor: runs the base-class copy constructor, then installs this class's vtable */
GAME_FN(0x5c1cea, THISCALL, void *, LengthError_CopyConstruct, (void *self, uint32_t arg)) {
    CALL(LogicError_CopyConstruct, self, arg);
    FIELD(void *, self, 0) = (void *)ADDR(LengthError_Vtable);
    return self;
}
