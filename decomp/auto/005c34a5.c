#include "../decomp.h"

/* scans backward through 0x14-byte records for signed-range matches, returning a record pointer and bounds */
GAME_FN(0x5c34a5, CDECLCALL, uint32_t, Exception_GetTryRange,
        (uint8_t *param_1, int32_t param_2, int32_t param_3,
         uint32_t *param_4, uint32_t *param_5)) {
    uint32_t count = *(uint32_t *)(param_1 + 0x0c);
    uint32_t base = *(uint32_t *)(param_1 + 0x10);
    uint32_t esi = count;
    uint32_t last = count;
    uint32_t prev = count;

    if (param_2 >= 0) {
        for (;;) {
            if (esi == 0xffffffffu) {
                CALL(Crt_Inconsistency);
            }
            esi = esi - 1u;
            uint32_t off = esi * 0x14u;
            int match = 0;
            if (*(int32_t *)(base + off + 4u) < param_3) {
                if (param_3 <= *(int32_t *)(base + off + 8u)) {
                    match = 1;
                }
            }
            if (!match && esi == 0xffffffffu) {
                match = 1;
            }
            if (match) {
                prev = last;
                param_2 = param_2 - 1;
                last = esi;
            }
            if (param_2 < 0) {
                break;
            }
        }
    }

    esi = esi + 1u;
    *param_4 = esi;
    *param_5 = prev;
    if (prev > count || esi > prev) {
        CALL(Crt_Inconsistency);
    }
    return base + esi * 0x14u;
}
