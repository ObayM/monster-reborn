#include "../types/duel.h"

/* how many equip cards, held monsters and the like still lie behind this one */
GAME_FN(0x56d5c0, CDECLCALL, uint32_t, Monster_CountEquips, (uint32_t player, uint32_t place)) {
    uint32_t result = 0;
    uint32_t table_off = (player & 1u) * 0xd44u + place * 0x90u;
    uint32_t count = GAME_VAR(uint16_t, ADDR(Place_LinkCount) + table_off);
    uint32_t i;

    for (i = 0; i < count; ++i) {
        uint32_t entry_off = table_off + i * 2u;
        uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, ADDR(Place_LinkKind) + entry_off) & 0x0fu);
        uint16_t from = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + entry_off);

        if (kind == LINK_EQUIP || kind == LINK_EQUIP_MARK || kind == LINK_ABSORBED) {
            uint32_t other_off = (from & 1u) * 0xd44u + (from >> 8 & 0xffu) * 0x90u;

            if ((GAME_VAR(uint32_t, ADDR(Place_Card) + other_off) & 0xfffu) != 0)
                result++;
        }
    }

    return result;
}
