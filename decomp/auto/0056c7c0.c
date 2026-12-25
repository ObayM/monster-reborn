#include "../decomp.h"

/* Removes an entry from the selected table, copies it out, and shifts later entries down. */
GAME_FN(0x56c7c0, CDECLCALL, uint32_t, Table_RemoveAt, (uint32_t param_1, int32_t param_2, uint32_t *out)) {
    uint32_t selector = param_1 & 1u;
    uint8_t *count_ptr = (uint8_t *)(Player_GraveCount + selector * 0xd44u);
    uint32_t initial_count = (uint32_t)*count_ptr;

    if (param_2 >= (int32_t)initial_count) {
        return 0;
    }

    uint32_t entry_addr = Player_Grave + selector * 0xd44u + 4u * (uint32_t)param_2;
    CALL(CopyWord_5675c0, out, (uint32_t *)entry_addr);

    uint16_t oldw = *(uint16_t *)count_ptr;
    uint32_t oldlow = (uint32_t)(uint8_t)oldw;
    uint32_t small = ((oldlow - 1u) & 0xffu) ^ oldlow;
    uint16_t neww = (uint16_t)((uint32_t)oldw ^ small);
    *(uint16_t *)count_ptr = neww;
    uint32_t new_count = (uint32_t)(uint8_t)neww;

    if (param_2 >= (int32_t)new_count) {
        return 1;
    }

    int32_t idx = param_2;
    uint32_t cur_addr = entry_addr;
    for (;;) {
        CALL(CopyWord_5675c0, (uint32_t *)cur_addr, (uint32_t *)(cur_addr + 4u));
        uint32_t count_now = (uint32_t)*count_ptr;
        idx++;
        cur_addr += 4u;
        if (!(idx < (int32_t)count_now)) {
            break;
        }
    }

    return 1;
}
