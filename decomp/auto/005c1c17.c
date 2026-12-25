#include "../decomp.h"

/* constructor: copies a byte field and string data from the argument and installs the vtable */
GAME_FN(0x5c1c17, THISCALL, uint32_t, LogicError_CopyConstruct, (uint32_t self, uint32_t arg)) {
    CALL(StrObj_Construct, self, arg);

    FIELD(uint8_t, self, 0x0c) = FIELD(uint8_t, arg, 0x0c);

    CALL(String_Tidy, self + 0x0c, 0);
    CALL(String_AssignSub, self + 0x0c, arg + 0x0c, 0, String_NoPosition);

    FIELD(uint32_t, self, 0x00) = ADDR(LogicError_Vtable);
    return self;
}
