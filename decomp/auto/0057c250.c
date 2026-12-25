#include "../decomp.h"

/* Validates a table entry selected by param2 and compares a flag bit in param1 against param2's low byte */
GAME_FN(0x57c250, CDECLCALL, uint32_t, sub_57c250, (uint32_t param1, uint32_t param2)) {
    uint32_t high_byte = (param2 >> 8) & 0xffu;
    uint32_t low_byte = param2 & 0xffu;

    if (high_byte < 5u) {
        return 0;
    }

    uint32_t entry = *(const uint32_t *)(Place_Card
                                         + high_byte * 0x90u
                                         + (low_byte & 1u) * (0x351u * 4u));

    if ((entry & 0xfffu) == 0) {
        return 0;
    }

    return ((*(const uint8_t *)(param1 + 2u) & 1u) != low_byte) ? 1u : 0u;
}
