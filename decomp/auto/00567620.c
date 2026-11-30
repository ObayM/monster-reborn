#include "../decomp.h"

/* returns whether the card id of the given card is in a special set (id 0x280 depends on param_2 != 1) */
GAME_FN(0x567620, CDECLCALL, uint32_t, Card_IsSpecial_567620, (uint32_t card, int32_t param_2)) {
    uint32_t id = CALL_CDECL(0x4022e0, card) & 0xffff;

    if (id > 0x262) {
        if (id > 0x4e8) {
            switch (id) {
            case 0x51b: case 0x532: case 0x539: case 0x53a:
            case 0x59b: case 0x59c: case 0x5e8: case 0x5f1: case 0x5f4:
                return 1;
            default:
                return 0;
            }
        }
        if (id >= 0x4e6) return 1;
        if (id <= 0x418) {
            if (id == 0x418) return 1;
            switch (id) {
            case 0x280:
                return param_2 != 1;
            case 0x2d9: case 0x2db: case 0x2fa:
                return 1;
            default:
                return 0;
            }
        }
        if (id == 0x452 || id == 0x45c || id == 0x48b) return 1;
        return 0;
    }
    if (id == 0x262) return 1;
    if (id > 0x1d4) {
        switch (id) {
        case 0x1e9: case 0x1f4: case 0x21b: case 0x21c: case 0x231:
        case 0x246: case 0x249: case 0x24e: case 0x259:
            return 1;
        default:
            return 0;
        }
    }
    if (id == 0x1d4) return 1;
    if (id > 0xdf) {
        if (id == 0x109 || id == 0x1ab || id == 0x1cd) return 1;
        return 0;
    }
    if (id == 0xdf) return 1;
    switch (id) {
    case 0x27: case 0x52: case 0x53: case 0x65: case 0xaa:
        return 1;
    default:
        return 0;
    }
}
