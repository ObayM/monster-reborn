#include "../decomp.h"

/* Gives each of the eight drawn piles (deck, fusion, graveyard, banished, both players) its card count and top card */
GAME_FN(0x41e5d0, THISCALL, void, CardViews_SyncPiles, (uint8_t *self)) {
    uint8_t *slot = self + 0x184;
    uint32_t side_index;
    for (side_index = 0; side_index < 2; side_index++) {
        uint32_t player = side_index & 1;
        uint32_t player_offset = player * 0xd44;
        uint32_t card_array_index = player * 0x351;
        uint32_t count, spot_bits;
        uint32_t *pile;

        spot_bits = FIELD(uint16_t, slot, 0);
        count = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_HandCount) + player_offset) >> 8;
        FIELD(uint32_t, slot, 0x94) = count;
        if ((spot_bits & 0x3e) != 0x1a) {
            FIELD(uint16_t, slot, 0) =
                (uint16_t)((((count + 0x3ff) << 6 ^ spot_bits) & 0x3fc0) ^ spot_bits);
        }
        pile = (uint32_t *)(slot - 0x24);
        CALL_THIS(((uint32_t *)*pile)[4], pile,
                  FIELD(uint32_t, 0, ADDR(Player_Deck) + player_offset) & 0xfff);

        spot_bits = FIELD(uint16_t, slot, 0xc0);
        count = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_GraveCount) + player_offset) >> 8;
        FIELD(uint32_t, slot, 0x154) = count;
        if ((spot_bits & 0x3e) != 0x1a) {
            FIELD(uint16_t, slot, 0xc0) =
                (uint16_t)((((count + 0x3ff) << 6 ^ spot_bits) & 0x3fc0) ^ spot_bits);
        }
        count = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_GraveCount) + player_offset) >> 8;
        pile = (uint32_t *)(slot + 0x9c);
        CALL_THIS(((uint32_t *)*pile)[4], pile,
                  FIELD(uint32_t, 0, ADDR(Player_FusionCards) + (count + card_array_index) * 4) & 0xfff);

        spot_bits = FIELD(uint16_t, slot, 0x180);
        count = FIELD(uint8_t, 0, ADDR(Player_GraveCount) + player_offset);
        FIELD(uint32_t, slot, 0x214) = count;
        if ((spot_bits & 0x3e) != 0x1a) {
            FIELD(uint16_t, slot, 0x180) =
                (uint16_t)((((count + 0x3ff) << 6 ^ spot_bits) & 0x3fc0) ^ spot_bits);
        }
        count = FIELD(uint8_t, 0, ADDR(Player_GraveCount) + player_offset);
        pile = (uint32_t *)(slot + 0x15c);
        CALL_THIS(((uint32_t *)*pile)[4], pile,
                  FIELD(uint32_t, 0, ADDR(Player_GraveCards) + (count + card_array_index) * 4) & 0xfff);

        spot_bits = FIELD(uint16_t, slot, 0x240);
        count = FIELD(uint8_t, 0, ADDR(Player_BanishedCount) + player_offset);
        FIELD(uint32_t, slot, 0x2d4) = count;
        if ((spot_bits & 0x3e) != 0x1a) {
            FIELD(uint16_t, slot, 0x240) =
                (uint16_t)((((count + 0x3ff) << 6 ^ spot_bits) & 0x3fc0) ^ spot_bits);
        }
        count = FIELD(uint8_t, 0, ADDR(Player_BanishedCount) + player_offset);
        pile = (uint32_t *)(slot + 0x21c);
        CALL_THIS(((uint32_t *)*pile)[4], pile,
                  FIELD(uint32_t, 0, ADDR(Player_BanishedCards) + (count + card_array_index) * 4) & 0xfff);

        slot += 0x460;
    }
}
