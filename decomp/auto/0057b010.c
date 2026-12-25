#include "../decomp.h"

/* area/slot occupancy check: validates a table entry for a unit on a side, then scans a list */
GAME_FN(0x57b010, CDECLCALL, uint32_t, sub_57b010, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t off = idx * 0x90u + (side & 1) * 0xd44u;

    if ((*(uint16_t *)(Place_Card + off) & 0xfff) == 0) return 0;
    if ((int32_t)idx >= 5) return 0;
    if ((*(uint8_t *)(Place_Flags + off) & 2) == 0) return 0;

    if (CALL(Place_CanBeTargeted, side, idx) == 0) return 0;

    if ((int32_t)CALL(Monster_Attack, side, idx) > 0x7d0) return 0;

    int32_t count = (int32_t)((GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7f);
    if (count <= 0) return 0;

    for (int32_t i = 0; i < count; i++) {
        uint8_t type = *(uint8_t *)(Trigger_Kinds + (uint32_t)i);
        if (type >= 5 && type <= 7) {
            uint16_t w = *(uint16_t *)(Trigger_Places + (uint32_t)i * 4u);
            if (side == ((w >> 8) & 1) && idx == ((w >> 9) & 0xf)) return 1;
        }
    }
    return 0;
}
