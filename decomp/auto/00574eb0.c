#include "../decomp.h"

/* iterates a list of tile entries and dispatches matching entries to a handler */
GAME_FN(0x574eb0, CDECLCALL, void, sub_574eb0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t layer = param_1 & 1u;
    uint32_t index = param_2 * 0x90u + layer * 0xd44u;

    if (FIELD(uint16_t, (void *)Place_LinkCount, index) != 0) {
        uint32_t i = 0;
        uint32_t entry_addr = Place_LinkKind + index;

        do {
            uint8_t *entry = (uint8_t *)entry_addr;
            uint8_t tag = FIELD(uint8_t, entry, 0) & 0x0fu;
            uint16_t ax = FIELD(uint16_t, entry - 0x40, 0);

            if (tag == 5) {
                uint32_t cfg = FIELD(uint32_t, (void *)Place_Card, index) & 0xfffu;
                uint32_t lo = ax & 0xffu;
                uint32_t hi = (ax >> 8) & 0xffu;

                CALL(Place_Destroy, lo, hi, 1u, cfg);
            }

            ++i;
            entry_addr += 2;
        } while ((int32_t)i < (int32_t)(uint32_t)FIELD(uint16_t, (void *)Place_LinkCount, index));
    }
}
