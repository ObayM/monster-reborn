#include "../decomp.h"

/* posts a status event and forwards a packed 16-bit parameter pair to a subsystem */
GAME_FN(0x5784e0, CDECLCALL, void, sub_5784e0_5784e0, (uint32_t param_1, int32_t param_2)) {
    if (param_2 != 0) {
        if (param_2 > 0xffff) {
            param_2 = 0xffff;
        }
        uint32_t code = (param_1 != 0) ? 0x8000u : 0u;
        code |= 0x43;
        CALL_CDECL(0x5b9170, code, (uint32_t)param_2, 0, 1);
        uint32_t ecx = GAME_VAR(uint8_t, 0xa577fa) & 1;
        uint32_t packed = ((param_1 & 0xffff) << 16) | ((uint32_t)param_2 & 0xffff);
        CALL_CDECL(0x598590, ecx, 0x10, packed);
    }
}
