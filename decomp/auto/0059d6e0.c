#include "../decomp.h"

/* scans both players' 5 slots for card id 0x51a with the flag bits clear and fires Event_Post_5b9170 for each match */
GAME_FN(0x59d6e0, CDECLCALL, void, sub_59d6e0, (uint32_t shiftSel, uint32_t value)) {
    uint32_t side;
    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t slot = 5;
        uint32_t edi = SpellPlace_State + (side & 1) * 0x351 * 4;
        do {
            uint32_t id = CALL(Card_Kind, FIELD(uint32_t, edi, -0x8c) & 0xfff);
            if ((uint16_t)id == 0x51a) {
                uint32_t v = FIELD(uint32_t, edi, 0);
                uint32_t b = FIELD(uint8_t, edi, -0x86);
                if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    uint32_t a0 = (side != 0 ? 0x8000u : 0u) | 0x88u;
                    uint32_t a2 = value << ((shiftSel * 8) & 31);
                    CALL(Event_Post_5b9170, a0, slot, a2, 1);
                }
            }
            slot++;
            edi += 0x90;
        } while ((int32_t)slot < 10);
    }
}
