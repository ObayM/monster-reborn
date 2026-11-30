#include "../decomp.h"

/* checks whether a card id may be placed for player (p&1): id must differ from the slot's current one, or from all of slots 5..9 with at least 2 empty */
GAME_FN(0x5b0380, CDECLCALL, uint32_t, Card_CheckSlots_5b0380, (uint32_t p, uint32_t id)) {
    uint32_t side = p & 1;
    if ((uint16_t)CALL_CDECL(0x402700, id) == 2) {
        uint32_t v = GAME_VAR(uint32_t, 0xa56314 + side * 3396) & 0xfff;
        return (uint16_t)v != (uint16_t)id;
    }
    {
        int32_t empty = 0;
        int32_t i;
        uint32_t addr = 0xa56044 + side * 3396;
        for (i = 5; i < 10; i++) {
            uint32_t v = GAME_VAR(uint32_t, addr) & 0xfff;
            if (v == (id & 0xffff)) {
                return 0;
            }
            if (v == 0) {
                empty++;
            }
            addr += 0x90;
        }
        return empty > 1;
    }
}
