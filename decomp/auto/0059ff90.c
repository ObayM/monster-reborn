#include "../decomp.h"

/* searches a table of 6-byte entries for one whose id matches, builds a key from the card id and a flag bit, and returns the key if the lookup at 0x57ee80 accepts it, else 0 */
GAME_FN(0x59ff90, CDECLCALL, uint32_t, Table_FindKey_59ff90, (uint32_t unused, uint32_t flag, uint32_t id)) {
    int32_t i = 0;
    uint8_t *p = (uint8_t *)0x5efa44;
    while (i < GAME_VAR(int32_t, 0x5efa64)) {
        if (id == (uint32_t)FIELD(uint16_t, p, 2)) {
            uint32_t r = CALL_CDECL(0x402460, (uint32_t)FIELD(uint16_t, p, 0));
            uint32_t key = (r & 0xffff) | (flag << 31) | 0x5f0000;
            if (CALL_CDECL(0x57ee80, key, 0, 0) != 0) {
                return key;
            }
        }
        i++;
        p += 6;
    }
    return 0;
}
