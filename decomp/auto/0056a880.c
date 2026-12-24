#include "../decomp.h"

/* Counts active, flagged entries whose low 12-bit value maps to kind 0x16 */
GAME_FN(0x56a880, CDECLCALL, uint32_t, CountKind16Entries_56a880, (uint32_t param_1)) {
    uint32_t count = 0;
    uint8_t *entry = (uint8_t *)(0xa56044u + (param_1 & 1u) * 0xd44u);

    for (uint32_t i = 0; i < 5; i++, entry += 0x90) {
        if ((FIELD(uint32_t, entry, 0) & 0xfffu) != 0 &&
            (FIELD(uint8_t, entry, 6) & 2u) != 0) {
            uint32_t value = (uint32_t)FIELD(uint16_t, entry, 0) & 0xfffu;
            if ((CALL_CDECL(0x4025d0, value) & 0xffffu) == 0x16u) {
                count++;
            }
        }
    }
    return count;
}
