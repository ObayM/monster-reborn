#include "../decomp.h"

/* Searches the table selected by param_1&1 for an entry whose low 12 bits equal param_2&0xffff;
   on a match, copies that entry to param_3 and returns 1, otherwise returns 0 */
GAME_FN(0x568fa0, CDECLCALL, uint32_t, Table_FindAndCopy_568fa0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t sel = param_1 & 1;
    uint32_t off = sel * 0xD44u;
    uint32_t count = (uint32_t)(*(uint16_t *)(0xA55D68u + off)) >> 8;
    uint32_t *entry = (uint32_t *)(0xA56574u + off);
    uint32_t i = 0;

    if (count != 0) {
        uint32_t target = param_2 & 0xffff;
        do {
            if ((*entry & 0xfff) == target) {
                CALL_CDECL(0x5675c0, param_3, (uint32_t)entry);
                return 1;
            }
            i++;
            entry++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}
