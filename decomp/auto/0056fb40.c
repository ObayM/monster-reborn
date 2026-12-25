#include "../decomp.h"

/* scans a 2x11 table of candidate slots, returning (inner<<8)|outer or 0xffff if none */
GAME_FN(0x56fb40, CDECLCALL, uint32_t, sub_56fb40, (uint32_t param1, uint32_t param2))
{
    uint32_t table_index = param2 * 0x24u + (param1 & 1u) * 0x351u;

    if ((*(uint32_t *)(0xa55d74u + table_index * 4u) & 0xfffu) != 0u) {
        uint32_t outer;
        for (outer = 0; (int32_t)outer < 2; outer++) {
            uint32_t inner;
            for (inner = 0; inner <= 10u; inner++) {
                int32_t result = (int32_t)CALL(FindTableEntry_56dc10, outer, inner, param1, param2);
                if (result >= 0) {
                    return (inner << 8) | outer;
                }
            }
        }
    }
    return 0xffffu;
}
