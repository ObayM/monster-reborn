#include "../types/duel.h"

/* not blocked by Ground Collapse or a card that is away for a turn */
GAME_FN(0x569e10, CDECLCALL, uint32_t, Zone_IsUsable, (uint32_t player, uint32_t zone)) {
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    int32_t i = 0;
    /* the marks on the player itself: links[] at Player_MarkKind, the spot each link came from 0x40 bytes earlier */
    if (GAME_VAR(uint16_t, ADDR(Player_MarkCount) + off) != 0) {
        uint32_t mark = ADDR(Player_MarkKind) + off;
        do {
            if ((GAME_VAR(uint8_t, mark) & 0xf) == LINK_TARGET) {
                uint16_t from = GAME_VAR(uint16_t, mark - 0x40);
                uint32_t link_player = (from & 0xff) & 1;
                uint32_t link_place = (from >> 8) & 0xff;
                uint32_t link_off = link_place * 0x90 + link_player * 0xd44;
                uint32_t kind = CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + link_off) & 0xfff);
                if ((uint16_t)kind == KIND_GROUND_COLLAPSE && zone == GAME_VAR(uint8_t, mark + 1)) {
                    uint32_t state = GAME_VAR(uint32_t, ADDR(Place_State) + link_off);
                    uint8_t flags = GAME_VAR(uint8_t, ADDR(Place_Flags) + link_off);
                    /* face up, not negated, its effect not on the chain */
                    uint32_t active = (uint32_t)(flags >> 1) & ~(state >> 5) & ~(state >> 1);
                    if (active & 1)
                        return 0;
                }
            }
            i++;
            mark += 2;
        } while (i < (int32_t)GAME_VAR(uint16_t, ADDR(Player_MarkCount) + off));
    }
    /* a card banished as 0x40 keeps the zone it came from blocked until it returns */
    for (uint32_t other = 0; other < 2; other++) {
        uint32_t other_off = (other & 1) * 0xd44;
        int32_t count = GAME_VAR(uint8_t, ADDR(Player_BanishedCount) + other_off);
        if (count > 0) {
            uint32_t entry = ADDR(Player_BanishedHow) + other_off;
            int32_t k = 0;
            do {
                if (GAME_VAR(uint8_t, entry) == 0x40) {
                    uint32_t how = GAME_VAR(uint8_t, entry + 1);
                    if (player == (how & 1) && zone == (how >> 4))
                        return 0;
                }
                k++;
                entry += 2;
            } while (k < count);
        }
    }
    return 1;
}
