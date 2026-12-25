#include "../decomp.h"

/* constructor: runs base constructor, installs vtable at OutOfRange_Vtable, returns this */
GAME_FN(0x5c1dd2, THISCALL, uint32_t *, OutOfRange_CopyConstruct, (uint32_t *self, uint32_t param)) {
    CALL(LogicError_CopyConstruct, self, param);
    self[0] = ADDR(OutOfRange_Vtable);
    return self;
}
