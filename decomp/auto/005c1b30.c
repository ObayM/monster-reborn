#include "../decomp.h"

/* constructor for the class with vtable 0x5ddc64; builds the member string at +0xc */
GAME_FN(0x5c1b30, THISCALL, uint32_t, Ctor_5c1b30, (uint32_t self, uint32_t str)) {
    uint32_t local_pair[2];

    local_pair[0] = self;
    local_pair[1] = 0x5f23d4;
    CALL(RefStr_Construct, self, &local_pair[1]);

    *(uint8_t *)(self + 0xc) = *(uint8_t *)str;
    CALL(RefString_Release, self + 0xc, 0);
    CALL(String_AssignSub, self + 0xc, str, 0, GAME_VAR(uint32_t, String_NoPosition));

    *(uint32_t *)self = 0x5ddc64;
    return self;
}
