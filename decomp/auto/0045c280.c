#include "../types/duel.h"

typedef struct Point {
    uint32_t x;
    uint32_t y;
} Point;

/* the pair goes out as one 64 bit value, x in eax and y in edx */
static uint64_t Pair(uint32_t x, uint32_t y) {
    return (uint64_t)x | (uint64_t)y << 32;
}

/* where on the screen a place of a player is. A zone and index that add up to 10 or less are one table zone */
GAME_FN(0x45c280, CDECLCALL, uint64_t, Place_GetZonePos, (uint32_t player, int32_t zone, int32_t index)) {
    int32_t sum = (int32_t)((uint32_t)zone + (uint32_t)index);
    if (sum <= 10) {
        zone = sum;
        index = 0;
    }
    const Point *monsters = (const Point *)Place_MonsterPos;
    if ((uint32_t)zone > 15)
        return Pair(monsters[2].x, 300);
    uint32_t side = player == (~(uint32_t)Duel_Seats & 1) ? 1 : 0;

    switch ((uint32_t)zone) {
    case 0: case 1: case 2: case 3: case 4: {
        const Point *at = &monsters[(uint32_t)zone + side * 5];
        return Pair(at->x, at->y);
    }
    case 5: case 6: case 7: case 8: case 9: {
        const Point *at = &((const Point *)0x5db4e8)[(uint32_t)zone + side * 5];
        return Pair(at->x, at->y);
    }
    case PLACE_FIELD: {
        const Point *at = &((const Point *)Place_FieldSpellPos)[side];
        return Pair(at->x, at->y);
    }
    case PLACE_HAND: {
        int32_t count = Hand_CardCount[player];
        const Point *at = &((const Point *)Place_HandPos)[side];
        uint32_t x = at->x;
        uint32_t y = at->y;
        if (index < count)
            x = ((const Point *)Hand_PositionsFirst[player * 4])[index].x;
        return Pair(x, y);
    }
    case PLACE_FUSION: {
        const Point *at = &((const Point *)Place_FusionPos)[side];
        return Pair(at->x, at->y);
    }
    case PLACE_DECK: {
        const Point *at = &((const Point *)Place_DeckPos)[side];
        return Pair(at->x, at->y);
    }
    case PLACE_GRAVE: {
        const Point *at = &((const Point *)Place_GravePos)[side];
        return Pair(at->x, at->y);
    }
    case PLACE_BANISHED: {
        const Point *at = &((const Point *)Place_Zone15Pos)[side];
        return Pair(at->x, at->y);
    }
    default:
        return Pair(monsters[2].x, 300);
    }
}
