#include "../decomp.h"

/* returns 1 if the card passes a fixed set of id/type checks, else 0 */
GAME_FN(0x567a00, CDECLCALL, uint32_t, sub_567a00, (uint32_t param_1)) {
    uint32_t v;
    uint32_t id;

    if ((uint16_t)CALL_CDECL(0x4025d0, param_1) >= 0x15) return 0;
    v = CALL_CDECL(0x402740, param_1) & 0xffff;
    if (v == 0) return 0;
    if (v > 1 && v <= 3) return 1;
    id = CALL_CDECL(0x4022e0, param_1) & 0xffff;
    if (id <= 0x2d8) {
        if (id >= 0x2d6) return 1;
        if (id == 0x170) return 1;
        if (id < 0x170) {
            switch (id) {
            case 0x37: case 0x38: case 0x3e: case 0x42:
                return 1;
            default:
                return 0;
            }
        }
        if (id == 0x175 || id == 0x187) return 1;
        return 0;
    }
    if (id > 0x4b2) {
        if (id == 0x4e9) return 1;
        if (id > 0x5e9 && id <= 0x5ef) return 1;
        return 0;
    }
    if (id == 0x4b2 || id == 0x2e5 || id == 0x2fe || id == 0x34d) return 1;
    return 0;
}
