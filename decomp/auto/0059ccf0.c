#include "../types/events.h"

/* when Jinzo is summoned */
GAME_FN(0x59ccf0, CDECLCALL, void, Field_NegateTraps, (void)) {
    uint32_t group;

    for (group = 0; group < 2; group++) {
        uint32_t index;
        uint32_t player_bit = group & 1;
        uint32_t offset = player_bit + player_bit * 2;
        uint8_t *flags;

        offset = offset + offset * 8;
        offset <<= 1;
        offset -= player_bit;
        offset <<= 4;
        offset += player_bit;
        flags = (uint8_t *)ADDR(SpellPlace_Flags) + offset * 4;

        for (index = 5; index < 10; index++) {
            uint32_t kind = *(uint16_t *)(flags - 6) & 0xfff;

            if (kind != 0 && (*flags & 2) != 0) {
                if ((uint16_t)CALL(Card_Type, kind) == TYPE_TRAP) {
                    CALL(Event_Post, EVENT_OF(group, EVENT_NEGATE_PLACE), index, 1, 0);
                }
            }

            flags += 0x90;
        }
    }
}
