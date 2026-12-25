#include "../decomp.h"

/* scans two tables of 16-bit entries for one matching the given class bits, with an extra filter when param2 is 5..10 */
GAME_FN(0x57ea00, CDECLCALL, uint32_t, CheckEntry_57ea00, (uint32_t param1, int32_t param2)) {
    int32_t flag;
    int32_t count;
    int32_t i;
    uint16_t v;

    flag = (param2 >= 5 && param2 <= 10) ? 1 : 0;

    count = (int32_t)(GAME_VAR(uint32_t, Chain_Count) & 0xffff);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            v = *(uint16_t *)(0xa55b42 + i * 0x14);
            if (((uint32_t)(v & 1) == param1) &&
                ((uint32_t)((v >> 1) & 0x1f) == (uint32_t)param2)) {
                if (!flag || (v & 0x3000) == 0) {
                    return 1;
                }
            }
        }
    }

    count = (int32_t)(GAME_VAR(uint32_t, Waiting_Count) & 0xffff);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            v = *(uint16_t *)(0xa558c2 + i * 0x14);
            if (((uint32_t)(v & 1) == param1) &&
                ((uint32_t)((v >> 1) & 0x1f) == (uint32_t)param2)) {
                if (!flag || (v & 0x3000) == 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
