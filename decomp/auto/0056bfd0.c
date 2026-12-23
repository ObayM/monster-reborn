#include "../decomp.h"

/* looks up a card for a slot and checks its initial-handling/state flags */
GAME_FN(0x56bfd0, CDECLCALL, uint32_t, sub_56bfd0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t half = param_1 & 1;
    uint32_t idx = param_2 * 0x24 + half * 0x351;
    uint32_t packed = FIELD(uint32_t, (void *)0x00a55d74, idx * 4);
    uint32_t card = packed & 0xfff;
    uint32_t count = ((packed >> 12) & 1) + ((packed >> 24) & 0x7f) * 2;

    if (CALL_CDECL(0x56b440, card, count) != 0) {
        return 0;
    }

    uint32_t id = CALL_CDECL(0x4022e0, card) & 0xffff;

    if (id < 0x27a) {
        switch (id) {
        case 0x182:
        case 0x18c:
        case 0x18d:
        case 0x1a5:
        case 0x1e7:
            return 1;
        default:
            return 0;
        }
    }
    if (id == 0x27a) {
        return 1;
    }

    switch (id) {
    case 0x2d6:
    case 0x2d7:
    case 0x2d8:
    case 0x2fe:
        return CALL_CDECL(0x56a780, 1 - param_1) == 0;
    case 0x32c:
        return CALL_CDECL(0x56a810, 1 - param_1);
    default:
        return 0;
    }
}
