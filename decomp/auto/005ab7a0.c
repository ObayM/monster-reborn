#include "../decomp.h"

/* returns nonzero when a card ID is one of several special IDs or ranges */
GAME_FN(0x5ab7a0, CDECLCALL, uint32_t, Card_IsSpecialId_5ab7a0, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;

    if (id <= 0x34d) {
        if (id == 0x34d) return 1;

        if (id <= 0x175) {
            if (id == 0x175) return 1;
            if (id < 0x37) return 0;
            if (id <= 0x38) return 1;
            if (id == 0x42) return 1;
            return 0;
        }

        if (id < 0x2d6) return 0;
        if (id <= 0x2d8) return 1;
        if (id == 0x2fe) return 1;
        return 0;
    }

    if (id > 0x546) {
        if (id < 0x5ea) return 0;
        if (id <= 0x5f0) return 1;
        return 0;
    }

    if (id == 0x546) return 1;
    if (id == 0x4b2) return 1;
    if (id == 0x4e9) return 1;
    return 0;
}
