#include "../decomp.h"

/* masks each 16-bit word in [0xa53ccc, 0xa54582) with 0xc0ff, then clears three words */
GAME_FN(0x5bed00, CDECLCALL, uint32_t, sub_5bed00, (void)) {
    uint16_t *p = &GAME_VAR(uint16_t, 0xa53ccc);

    do {
        *p = (uint16_t)(*p & 0xc0ffu);
        ++p;
    } while ((uint32_t)p < 0xa54582u);

    GAME_VAR(uint16_t, 0xa54f3e) = 0;
    GAME_VAR(uint16_t, 0xa54f3c) = 0;
    GAME_VAR(uint16_t, 0xa54f40) = 0;
    return 0;
}
