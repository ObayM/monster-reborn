#include "../decomp.h"

/* updates a status flag after forwarding packed display parameters to another routine */
GAME_FN(0x407b30, CDECLCALL, uint32_t, sub_407b30, (void)) {
    uint32_t arg1 = (GAME_VAR(uint32_t, 0xa550a0) & 0xffff) >> 15;
    uint32_t arg2 = GAME_VAR(uint16_t, 0xa550a2);
    uint32_t arg3 = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
    uint32_t v;

    CALL_CDECL(0x486ce0, arg1, arg2, arg3);

    v = GAME_VAR(uint32_t, 0xa558ac);
    v &= 0xffffbfff;
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}
