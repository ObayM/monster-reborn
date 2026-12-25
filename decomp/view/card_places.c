/* Screen positions of zones, piles and hand cards */
#include "../types/duel.h"

GAME_EMPTY_INIT(0x45c0a0, Hand_StaticInit)

/* calls an init routine, then tail-calls the real handler */
GAME_FN(0x45c0d0, CDECLCALL, uint32_t, Hand_InitPositions, (void)) {
    CALL(Hand_ConstructPositions);
    return CALL(Hand_RegisterPositionsDtor);
}

/* constructs each entry of the static hand position table */
GAME_FN(0x45c0e0, CDECLCALL, uint32_t, Hand_ConstructPositions, (void)) {
    return CALL(Array_ConstructEach, ADDR(Hand_Positions), 0x10, 2, AT_Vector_ConstructElement, AT_Vector_Free);
}

/* registers the cleanup of the hand position table with the runtime */
GAME_FN(0x45c100, CDECLCALL, uint32_t, Hand_RegisterPositionsDtor, (void)) {
    return CALL(Exit_Register, AT_Hand_DestroyPositions);
}

/* one-time destruction of the static hand position table when the program exits */
GAME_FN(0x45c110, CDECLCALL, void, Hand_DestroyPositions, (void)) {
    uint8_t flags = Hand_PositionsInit;
    if (flags & 1) return;
    Hand_PositionsInit = flags | 1;
    CALL(Array_DestructEach, ADDR(Hand_Positions), 0x10, 2, AT_Vector_Free);
}

/* Screen position of a card in the hand or one of the piles, with the pile thickness applied. */
GAME_FN(0x45c140, CDECLCALL, uint64_t, Place_GetScreenPos, (uint32_t player, uint32_t place, int32_t index)) {
    uint32_t viewer = GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1;
    uint32_t other = viewer ^ 1;
    uint32_t side = player == other;
    uint32_t x, y;

    switch (place) {
    case PLACE_HAND:
        if (index < Hand_CardCount[player]) {
            uint32_t *positions = (uint32_t *)(uintptr_t)FIELD(uint32_t, (void *)ADDR(Hand_PositionsFirst), player * 16);
            x = positions[index * 2];
            y = positions[index * 2 + 1];
        } else {
            x = Place_HandPos[side * 2];
            y = Place_HandPos[side * 2 + 1];
        }
        break;

    case PLACE_FUSION: {
        if (index == 0)
            return CALL64(Place_GetZonePos, player, place, 0);
        x = Place_FusionPos[side * 2];
        y = Place_FusionPos[side * 2 + 1];
        uint32_t thickness = Pile_FusionThickness[player];
        if (player == viewer) x -= thickness; else x += thickness;
        y -= thickness;
        break;
    }

    case PLACE_DECK: {
        if (index != 0)
            return CALL64(Place_GetZonePos, player, place, index);
        x = Place_DeckPos[side * 2];
        y = Place_DeckPos[side * 2 + 1];
        uint32_t thickness = Pile_DeckThickness[player];
        if (player == viewer) x += thickness; else x -= thickness;
        y -= thickness;
        break;
    }

    case PLACE_GRAVE: {
        if (index == 0)
            return CALL64(Place_GetZonePos, player, place, 0);
        x = Place_GravePos[side * 2];
        y = Place_GravePos[side * 2 + 1];
        uint32_t thickness = Pile_GraveThickness[player];
        if (player == viewer) x += thickness; else x -= thickness;
        y -= thickness;
        break;
    }

    default:
        return CALL64(Place_GetZonePos, player, place, index);
    }

    return (uint64_t)y << 32 | x;
}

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

/* position (x in eax, y in edx) of a zone's first card; monster zones are nudged vertically by side */
GAME_FN(0x45c3b0, CDECLCALL, uint64_t, Place_GetFirstCardPos, (uint32_t player, int32_t zone)) {
    uint64_t pos = CALL64(Place_GetZonePos, player, zone, 0);
    if (zone < 5) {
        uint32_t bottom = player == (~GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1);
        uint32_t y = (uint32_t)(pos >> 32) - bottom * 16 + 8;
        pos = (uint64_t)y << 32 | (uint32_t)pos;
    }
    return pos;
}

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

/* Where card number index of a player's hand is drawn: x in the low half of the result, y in the high half */
GAME_FN(0x45c590, CDECLCALL, uint64_t, Hand_GetCardPos, (uint32_t player, int32_t index)) {
    uint32_t own = (player == (~Duel_Seats & 1));
    int32_t width = Hand_Width[player];
    int32_t count = Hand_CardCount[player];

    /* the viewer's own hand spreads to the left, the other player's to the right */
    int32_t spread = own ? width : (int32_t)(0u - (uint32_t)width);
    uint32_t x = Place_HandPos[own * 2] + (uint32_t)(spread / 2);

    if (count > 1) {
        int32_t step = index;
        if (own) step = (int32_t)(0u - (uint32_t)step);
        x += (uint32_t)((int32_t)((uint32_t)width * (uint32_t)step) / (count - 1));
    }

    return (uint64_t)Place_HandPos[own * 2 + 1] << 32 | x;
}

/* Records how many cards a hand shows and how wide the row is drawn, capped at half a screen */
GAME_FN(0x45c600, CDECLCALL, void, Hand_SetCardCount, (int32_t player, int32_t count)) {
    int32_t half = CardArt_FullWidth / 2;
    int32_t width = (half + 8) * count;
    if (width > 0x200) width = 0x200;
    Hand_CardCount[player] = count;
    Hand_Width[player] = width - half;
}

/* one x,y pair in a player's hand position list */
typedef struct { uint32_t x, y; } HandPos;

/* the std::vector of HandPos the game keeps for each player */
typedef struct {
    uint8_t alloc;
    uint32_t first, last, end;
} HandPosVec;

/* append a value returned by Hand_GetCardPos to the player's vector of 8-byte hand positions, growing it if needed */
GAME_FN(0x45c640, CDECLCALL, void, Hand_AddCardPos, (uint32_t player)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    HandPosVec *positions = (HandPosVec *)(ADDR(Hand_Positions) + player * 0x10);
    HandPos *new_pos = (HandPos *)(frame + 0x10);
    uint32_t *saved_size = (uint32_t *)(frame + 0xc);
    uint32_t card_count, last, old_last, first, growth, new_size, new_first, src, dest, count;
    uint64_t pos;

    card_count = (uint32_t)Hand_CardCount[player] + 1;
    Hand_CardCount[player] = card_count;
    CALL(Hand_SetCardCount, player, card_count);
    pos = CALL64(Hand_GetCardPos, player, (uint32_t)Hand_CardCount[player] - 1);
    new_pos->x = (uint32_t)pos;
    new_pos->y = (uint32_t)(pos >> 32);

    last = positions->last;
    old_last = last;
    if ((uint32_t)((int32_t)(positions->end - last) >> 3) >= 1) {
        CALL_THIS(AT_Vector8_CopyRange, positions, old_last, last, old_last + 8);
        last = positions->last;
        count = (uint32_t)(1 - ((int32_t)(last - old_last) >> 3));
        CALL_THIS(AT_Vector8_FillCopy, positions, last, count, new_pos);
        last = positions->last;
        if (old_last != last) {
            do {
                ((HandPos *)old_last)->x = new_pos->x;
                ((HandPos *)old_last)->y = new_pos->y;
                old_last += 8;
            } while (old_last != last);
            last = positions->last;
        }
        positions->last = last + 8;
        return;
    }

    first = positions->first;
    if (first == 0 || (uint32_t)((int32_t)(last - first) >> 3) <= 1)
        growth = 1;
    else
        growth = (uint32_t)((int32_t)(last - first) >> 3);
    new_size = (first == 0) ? 0 : (uint32_t)((int32_t)(last - first) >> 3);
    new_size += growth;
    *saved_size = new_size;
    growth = ((int32_t)new_size < 0) ? 0 : new_size;
    new_first = CALL(Mem_Alloc, growth * 8);
    dest = new_first;
    src = positions->first;
    while (src != old_last) {
        CALL(ComMap_CopyPair, dest, src);
        src += 8;
        dest += 8;
    }
    CALL_THIS(AT_Vector8_FillCopy, positions, dest, 1, new_pos);
    dest += 8;
    CALL_THIS(AT_Vector8_CopyRange, positions, old_last, positions->last, dest);
    CALL_THIS(AT_Vector8_DestroyNothing, positions, positions->first, positions->last);
    CALL(Mem_Free, positions->first);
    first = positions->first;
    positions->end = new_first + *saved_size * 8;
    if (first == 0) {
        positions->first = new_first;
        positions->last = new_first + 8;
    } else {
        uint32_t old_size = (uint32_t)((int32_t)(positions->last - first) >> 3);
        positions->first = new_first;
        positions->last = new_first + old_size * 8 + 8;
    }
}

/* removes the entry at pos (8-byte elements) from the idx-th vector, shifts the rest down, shrinks it and calls the follow-up fixup */
GAME_FN(0x45c840, CDECLCALL, uint32_t, Hand_RemoveCardPos, (uint32_t idx, uint32_t pos)) {
    uint32_t off = idx << 4;
    uint32_t dst = GAME_VAR(uint32_t, ADDR(Hand_PositionsFirst) + off) + pos * 8;
    uint32_t end = GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off);
    uint32_t src = dst + 8;
    if (src != end) {
        do {
            FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
            src += 8;
            FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, -4);
            dst += 8;
        } while (src != end);
    }
    uint32_t newLast = GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off) - 8;
    GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off) = newLast;
    uint32_t count = GAME_VAR(uint32_t, ADDR(Hand_CardCount) + idx * 4) - 1;
    GAME_VAR(uint32_t, ADDR(Hand_CardCount) + idx * 4) = count;
    return CALL(Hand_SetCardCount, idx, count);
}

/* eases the hand entries toward the targets from Hand_GetCardPos, lifting the card being dragged out of its row */
static uint32_t ease_toward(uint32_t cur, uint32_t target)
{
    uint32_t scaled = (cur - target) * 3u;
    uint32_t correction = (0u - (scaled >> 31)) & 3u;
    uint32_t quotient = scaled + correction;

    quotient = (quotient >> 2) | ((quotient & 0x80000000u) ? 0xc0000000u : 0u);
    return quotient + target;
}

GAME_FN(0x45c8b0, CDECLCALL, void, Hand_EaseCardPositions, (void)) {
    uint32_t spot[4] = { 0, 0, 0, 0xffffffff };
    uint32_t picked_player = 0xffffffff;
    uint32_t picked_index;

    /* the spot word: bit 0 is the player, bits 1-5 the place, bits 6-13 the card in it */
    if (Cursor_CardObject != 0) {
        uint16_t *out = (uint16_t *)CALL(CardView_GetSpot, Cursor_CardObject, spot);
        uint16_t word = *out;
        if ((word >> 1 & 0x1f) == PLACE_HAND) {
            picked_player = word & 1;
            spot[3] = (word >> 6) & 0xff;
        }
    }
    picked_index = spot[3];

    for (uint32_t player = 0; player < 2; player++) {
        for (int32_t card = 0; card < Hand_CardCount[player]; card++) {
            int32_t *entry = (int32_t *)(Hand_PositionsFirst[player * 4] + card * 8);
            uint64_t pos = CALL64(Hand_GetCardPos, player, card);
            int32_t x = (int32_t)pos;
            int32_t y = (int32_t)(pos >> 32);

            if (player == picked_player && card == picked_index) {
                y += (picked_player == SEATS.viewer) ? -32 : 32;
            }

            entry[0] = ease_toward(entry[0], x);
            entry[1] = ease_toward(entry[1], y);
        }
    }
}
