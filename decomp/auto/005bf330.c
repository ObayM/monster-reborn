#include "../types/duel.h"

/* the spot on screen nearest to a given one, among the cards of another place */
GAME_FN(0x5bf330, THISCALL, int32_t, Pointer_FindNearest,
        (void *self, int32_t player, int32_t place, int32_t index, int32_t to_player, int32_t to_place))
{
    uint32_t buf[2];
    uint32_t base;
    uint32_t hand_shift = 0;
    int32_t count;
    int32_t result = 0;
    int32_t best = 9999;
    int32_t i;

    if (place == to_place && player == to_player)
        return index;

    base = CALL(Place_GetScreenPos, player, place, index);

    if (place == PLACE_HAND) {
        uint32_t offsets = CALL_THIS(AT_Cursor_GetHandOffset, self, buf, player);
        base += *(uint32_t *)offsets;
        (void)*(uint32_t *)(offsets + 4);
    }

    switch (to_place) {
    case PLACE_MONSTER: case 1: case 2: case 3: case 4:
    case PLACE_SPELL: case 6: case 7: case 8: case 9:
        count = 5;
        break;
    case PLACE_FIELD: case PLACE_FUSION: case PLACE_DECK: case PLACE_GRAVE: case PLACE_BANISHED:
        count = 1;
        break;
    case PLACE_HAND: {
        /* the cards just drawn: a vector of 16-byte views at Duel_CardViews + to_player * 0x460 */
        uint32_t views = (uint32_t)to_player * 0x460u + Duel_CardViews;
        uint32_t offsets;
        uint32_t begin = FIELD(uint32_t, (void *)views, 4);

        if (begin == 0) {
            count = 0;
        } else {
            uint32_t end = FIELD(uint32_t, (void *)views, 8);
            uint32_t diff = end - begin;
            count = (int32_t)((diff >> 4) | ((diff & 0x80000000u) ? 0xf0000000u : 0u));
        }

        offsets = CALL_THIS(AT_Cursor_GetHandOffset, self, buf, to_player);
        hand_shift = *(uint32_t *)offsets;
        (void)*(uint32_t *)(offsets + 4);
        break;
    }
    default:
        count = to_player;
        break;
    }

    for (i = 0; i < count; ++i) {
        uint32_t spot = CALL(Place_GetScreenPos, to_player, to_place, i);
        uint32_t delta = spot - base + hand_shift;
        uint32_t mask = (delta & 0x80000000u) ? 0xffffffffu : 0u;
        uint32_t distance = (delta ^ mask) - mask;

        if ((int32_t)distance < best) {
            result = i;
            best = (int32_t)distance;
        }
    }

    return result;
}
