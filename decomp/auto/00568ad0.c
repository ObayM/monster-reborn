#include "../decomp.h"

/* Searches an indexed table for an entry whose packed bits [30:24] and [12] match the given value */
GAME_FN(0x568ad0, CDECLCALL, int, sub_568ad0, (uint32_t param_1, int32_t param_2)) {
    uint32_t off = (param_1 & 1u) * 0xd44u;
    uint32_t count = *(uint8_t *)(Player_GraveCount + off);

    if (count == 0) {
        return -1;
    }

    uint32_t *entry = (uint32_t *)(Player_Grave + off);
    for (uint32_t i = 0; i < count; i++, entry++) {
        uint32_t v = *entry;
        uint32_t packed = ((v >> 12) & 1u) + (((v >> 24) & 0x7fu) * 2u);
        if (packed == (uint32_t)param_2) {
            return (int)i;
        }
    }

    return -1;
}
