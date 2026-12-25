#include "../decomp.h"

/* Scans a per-index entry table and invokes the handler when a matching entry type is found. */
GAME_FN(0x56abe0, CDECLCALL, void, sub_56abe0,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t lo = param_1 & 0xff;
    uint32_t hi = (param_1 >> 8) & 0xff;
    uint32_t sel = lo & 1;
    uint32_t off = sel * 0xd44 + hi * 0x90;
    uint8_t *slot = (uint8_t *)(uintptr_t)(Place_LinkCount + off);
    int32_t i = 0;

    if (*(uint16_t *)slot == 0) {
        return;
    }

    do {
        uint8_t *entry = slot + 2 + (uint32_t)i * 2;
        uint8_t type = (*(uint8_t *)(entry + 0x40)) & 0xf;

        if (type >= 1 && type <= 8 && type != 3 &&
            *(uint16_t *)entry == (uint16_t)param_2) {
            CALL(Place_RemoveLink, lo, hi, (uint32_t)i);
            if (param_3 == 0) {
                return;
            }
            continue;
        }

        i++;
    } while (i < (int32_t)*(uint16_t *)slot);
}
