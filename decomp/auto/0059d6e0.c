#include "../types/events.h"

/* Gives every face-up Coffin Seller on the table the given value, shifted into the byte the caller picked */
GAME_FN(0x59d6e0, CDECLCALL, void, Field_CountCoffinSeller, (uint32_t shift_selector, uint32_t value)) {
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t slot = 5;
        uint8_t *place = (uint8_t *)(ADDR(SpellPlace_State) + (side & 1) * 0xd44);
        do {
            uint32_t id = CALL(Card_Kind, FIELD(uint32_t, place, -0x8c) & 0xfff);
            if ((uint16_t)id == KIND_COFFIN_SELLER) {
                uint32_t state = FIELD(uint32_t, place, 0);
                uint32_t flags = FIELD(uint8_t, place, -0x86);
                /* face up, not negated and its effect is not on the chain */
                if (((flags >> 1) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot,
                        value << ((shift_selector * 8) & 31), 1);
                }
            }
            slot++;
            place += 0x90;
        } while ((int32_t)slot < 10);
    }
}
