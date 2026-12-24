#include "../decomp.h"

/* searches the card slot table for the entry whose 13-bit id field matches the card id, returning its index or -1 */
GAME_FN(0x598ed0, CDECLCALL, int32_t, Card_FindSlotById_598ed0, (uint32_t idx)) {
    uint32_t *entry = (uint32_t *)0x5ed060;
    int32_t i = 0;

    if ((*entry & 0x3ffe000) != 0) {
        for (;;) {
            uint32_t id = CALL_CDECL(0x4022e0, idx);
            uint32_t cur = *entry;
            if ((uint16_t)((cur >> 13) & 0x1fff) == (uint16_t)id) {
                return i;
            }
            uint32_t next = entry[1];
            entry++;
            i++;
            if ((next & 0x3ffe000) == 0) {
                break;
            }
        }
    }
    return -1;
}
