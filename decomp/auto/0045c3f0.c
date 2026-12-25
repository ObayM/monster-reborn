#include "../types/duel.h"

/* The y coordinate Place_GetFirstCardPos gives for the first card of a zone. The callee returns the x,y
 * pair in EAX:EDX and only EDX is used, which the CALL_ macros cannot return */
static int32_t FirstCardPos_Y(uint32_t player, uint32_t zone) {
    uint64_t pos = CALL64(Place_GetFirstCardPos, player, zone);
    return (int32_t)(pos >> 32);
}

/* Which table spot lies under a screen point, as TABLE_SPOT(player, place), 0xffffffff if it misses the table. */
GAME_FN(0x45c3f0, CDECLCALL, uint32_t, Place_FromScreenPoint, (int32_t x, int32_t y)) {
    uint32_t player;

    if (y < 300) {
        player = SEATS.viewer ^ 1;
        y = 600 - y;
    } else {
        player = SEATS.viewer;
    }

    int32_t card_width = (int32_t)Place_MonsterPos[2] - (int32_t)Place_MonsterPos[0];
    int32_t spell_row_y = FirstCardPos_Y(SEATS.viewer, PLACE_SPELL);
    int32_t row_height = spell_row_y - FirstCardPos_Y(SEATS.viewer, PLACE_MONSTER);
    int32_t offset_x = card_width / 2 - (int32_t)Place_MonsterPos[0] + x;
    int32_t monster_row_y = FirstCardPos_Y(SEATS.viewer, PLACE_MONSTER);
    int32_t offset_y = row_height / 2 - monster_row_y + y;

    if (offset_x <= -card_width || offset_x >= card_width * 6 || offset_y >= row_height * 2) return 0xffffffff;

    int32_t column = (offset_x + card_width) / card_width - 1;
    if (player != SEATS.viewer) column = 4 - column;

    if (column == -1) {
        if (offset_y < 0) return TABLE_SPOT(player ^ 1, PLACE_BANISHED);
        return TABLE_SPOT(player, offset_y / row_height >= 1 ? PLACE_FUSION : PLACE_FIELD);
    }
    if (column == 5) {
        if (offset_y < 0) return TABLE_SPOT(player, PLACE_BANISHED);
        return TABLE_SPOT(player, offset_y / row_height >= 1 ? PLACE_DECK : PLACE_GRAVE);
    }
    return TABLE_SPOT(player, (offset_y / row_height * 5 + column) & 0xff);
}
