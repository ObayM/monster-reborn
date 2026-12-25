#include "../decomp.h"

GAME_FN(0x56bfd0, CDECLCALL, uint32_t, Monster_AttacksDirectly, (uint32_t param_1, uint32_t param_2)) {
    uint32_t half = param_1 & 1;
    uint32_t idx = param_2 * 0x24 + half * 0x351;
    uint32_t packed = FIELD(uint32_t, (void *)ADDR(Place_Card), idx * 4);
    uint32_t card = packed & 0xfff;
    uint32_t count = ((packed >> 12) & 1) + ((packed >> 24) & 0x7f) * 2;

    if (CALL(Card_IsProhibited, card, count) != 0) {
        return 0;
    }

    uint32_t id = CALL(Card_Kind, card) & 0xffff;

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
        return CALL(Field_HasActiveToon, 1 - param_1) == 0;
    case 0x32c:
        return CALL(Field_LetsDrillagoPass, 1 - param_1);
    default:
        return 0;
    }
}
