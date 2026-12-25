#include "../decomp.h"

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
