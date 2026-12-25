#include "../types/duel.h"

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
