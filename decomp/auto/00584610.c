#include "../decomp.h"

/* dispatches based on a flag field; either forwards to 0x584500 or invokes 0x575900 with extracted fields */
GAME_FN(0x584610, CDECLCALL, uint32_t, sub_584610, (void *param_1, uint32_t param_2)) {
    uint16_t flags = *(uint16_t *)((uint8_t *)param_1 + 2);

    if ((flags & 0x3000) != 0x2000) {
        return CALL_CDECL(0x584500, param_1, param_2);
    }

    uint16_t field4 = *(uint16_t *)((uint8_t *)param_1 + 4);
    uint32_t arg1 = (uint32_t)flags & 1;
    uint32_t arg2 = ((uint32_t)field4 >> 5) & 0xff;

    uint32_t r = CALL_CDECL(0x575900, arg1, arg2, 1);
    return r & 0xffff0000u;
}
