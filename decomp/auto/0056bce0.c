#include "../types/duel.h"

/* by The Regulation of Tribe: looks for an active one in either player's spell zone; the pointer sits on a
 * Place's state field, so its card lies 0x8c behind it */
GAME_FN(0x56bce0, CDECLCALL, uint32_t, Race_IsForbidden, (uint32_t param)) {
    uint32_t side;
    for (side = 0; side < 2; side++) {
        uint8_t *place = (uint8_t *)ADDR(SpellPlace_State) + (side & 1) * 0x351 * 4;
        int i;
        for (i = 5; i < 10; i++, place += 0x90) {
            if ((FIELD(uint32_t, place, -0x8c) & 0xfff) != 0) {
                uint32_t state = FIELD(uint32_t, place, 0);
                uint32_t flags = FIELD(uint8_t, place, -0x86);
                /* face up, not negated and not on the chain */
                if ((((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) != 0) {
                    uint32_t kind = (uint32_t)CALL(Card_Kind, (uint32_t)(FIELD(uint16_t, place, -0x8c) & 0xfff));
                    if ((uint16_t)kind == KIND_THE_REGULATION_OF_TRIBE && FIELD(uint16_t, place, -0x84) == (uint16_t)param) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
