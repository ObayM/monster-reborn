#include "../decomp.h"

/* finds the index of a card slot whose 12-bit field and flag bit match, or -1 */
GAME_FN(0x5afd90, CDECLCALL, int32_t, Card_FindSlot_5afd90, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL_CDECL(0x402460, param_2) & 0xffff;
    uint32_t count = (uint32_t)GAME_VAR(uint16_t, 0xa585a4) & 0xffff;
    int32_t i = 0;

    if (count == 0)
        return -1;

    do {
        if (CALL_CDECL(0x5afc10, (uint32_t)i) == 0) {
            uint32_t v = GAME_VAR(uint32_t, 0xa582a4 + (uint32_t)i * 4);
            if ((v & 0xfff) == id && ((v >> 0xc) & 1) == param_1)
                return i;
        }
        i++;
    } while (i < (int32_t)count);

    return -1;
}
