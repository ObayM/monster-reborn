#include "../decomp.h"

/* checks whether any map/level entry for columns 5..9 of either of two tables is active */
GAME_FN(0x583180, CDECLCALL, int32_t, sub_583180, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    if (param_3 == 0) {
        for (int32_t ebx = 0; ebx < 2; ebx++) {
            uint32_t edi = SpellPlace_Card + (uint32_t)(ebx & 1) * 3396;
            for (int32_t esi = 5; esi < 10; esi++) {
                uint32_t edx = *(const uint32_t *)edi & 0xfff;
                if (CALL(Card_IsLasting, (uint32_t)ebx, (uint32_t)esi, (int32_t)edx) != 0) {
                    return 1;
                }
                edi += 0x90;
            }
        }
    }
    return 0;
}
