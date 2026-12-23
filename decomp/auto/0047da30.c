#include "../decomp.h"

/* counts entries whose 16-bit card-pack result is nonzero and how many have a nonzero adjacent flag byte */
GAME_FN(0x47da30, CDECLCALL, uint32_t, CardPack_CountFlagged_47da30, (uint32_t *outFlagged, uint32_t *outMatched)) {
    uint32_t matched = 0;
    uint32_t flagged = 0;
    int32_t addr = (int32_t)0xa53cceu;
    const int32_t end = (int32_t)0xa54582u;
    int32_t index = 1;

    do {
        uint32_t entry = CALL_CDECL(0x4024e0, index);
        uint32_t mask = CALL_CDECL(0x5bea40);

        if ((uint16_t)(entry & mask) != 0) {
            uint8_t flag = *(const uint8_t *)(uintptr_t)addr;
            matched++;
            flagged += (flag != 0) ? 1u : 0u;
        }

        addr += 2;
        index++;
    } while (addr < end);

    *outFlagged = flagged;
    *outMatched = matched;
    return (uint32_t)(uintptr_t)outMatched;
}
