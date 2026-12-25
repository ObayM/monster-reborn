#include "../decomp.h"

/* by The Regulation of Tribe */
GAME_FN(0x56bce0, CDECLCALL, uint32_t, Race_IsForbidden, (uint32_t param)) {
    uint32_t side;
    for (side = 0; side < 2; side++) {
        uint8_t *p = (uint8_t *)ADDR(SpellPlace_State) + (side & 1) * 0x351 * 4;
        int i;
        for (i = 5; i < 10; i++, p += 0x90) {
            if ((FIELD(uint32_t, p, -0x8c) & 0xfff) != 0) {
                uint32_t v = FIELD(uint32_t, p, 0);
                uint32_t b = FIELD(uint8_t, p, -0x86);
                if ((((b >> 1) & ~(v >> 5) & ~(v >> 1)) & 1) != 0) {
                    uint32_t id = (uint32_t)CALL(Card_Kind, (uint32_t)(FIELD(uint16_t, p, -0x8c) & 0xfff));
                    if ((uint16_t)id == 0x47a && FIELD(uint16_t, p, -0x84) == (uint16_t)param) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
