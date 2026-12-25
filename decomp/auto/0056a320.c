#include "../types/duel.h"

/* the spell and trap places: count face-up ones, face-down ones, the field spell too */
GAME_FN(0x56a320, CDECLCALL, uint32_t, Field_CountSpells, (uint32_t player, int32_t want_up, int32_t want_down, int32_t with_field)) {
    uint32_t count = 0;
    int32_t limit = (with_field != 0) + 10;
    uint32_t place = PLACE_SPELL;
    uint32_t base = (player & 1) * 0xd44;
    if (limit > PLACE_SPELL) {
        uint32_t spot = place;
        for (;;) {
            uint32_t offset = spot * 0x90 + base;
            if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) != 0) {
                uint32_t up_bit = GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 2;
                int count_it;
                if (want_up == 0) {
                    if (want_down == 0) count_it = 1;
                    else count_it = (up_bit == 0);
                } else {
                    if (want_down != 0) count_it = 1;
                    else count_it = (up_bit != 0);
                }
                if (count_it) count++;
            }
            place++;
            spot = place & 0xffff;
            if (!((int32_t)spot < limit)) break;
        }
    }
    return count & 0xffff;
}
