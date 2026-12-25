#include "../decomp.h"

/* constructor for the class with vtable LogicError_Vtable; builds the member string at +0xc */
GAME_FN(0x5c1b30, THISCALL, uint32_t, LogicError_Construct, (uint32_t self, uint32_t str)) {
    uint32_t local_pair[2];

    local_pair[0] = self;
    local_pair[1] = ADDR(String_Blank);
    CALL(RefStr_Construct, self, &local_pair[1]);

    *(uint8_t *)(self + 0xc) = *(uint8_t *)str;
    CALL(String_Tidy, self + 0xc, 0);
    CALL(String_AssignSub, self + 0xc, str, 0, String_NoPosition);

    *(uint32_t *)self = ADDR(LogicError_Vtable);
    return self;
}
