#include "../decomp.h"

/* checks whether the current side/state allows the queried unit type and passes a lookup check */
GAME_FN(0x582ae0, CDECLCALL, uint32_t, sub_582ae0, (void *param)) {
    uint32_t flags = GAME_VAR(uint32_t, Battle_State);
    uint32_t side = flags & 1u;
    uint32_t group = (flags >> 8) & 7u;
    uint32_t type = ((uint32_t)FIELD(uint16_t, param, 2) >> 6) & 0x3fu;
    uint32_t offset;

    if (type < 0x12u || type > 0x13u) {
        return 0;
    }

    offset = group * 0x90u + side * 0xd44u;

    if ((*(uint32_t *)((uint8_t *)(uintptr_t)Place_Card + offset) & 0xfffu) == 0) {
        return 0;
    }
    if ((*(uint8_t *)((uint8_t *)(uintptr_t)Place_Flags + offset) & 2u) == 0) {
        return 0;
    }

    return CALL(Place_CanBeTargeted, side, group) != 0 ? 1u : 0u;
}
