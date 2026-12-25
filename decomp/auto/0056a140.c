#include "../types/duel.h"

/* may this player tribute the card in this place, Soul Exchange taken into account */
GAME_FN(0x56a140, CDECLCALL, uint32_t, Place_CanTribute, (uint32_t player, uint32_t owner, int32_t place)) {
    uint32_t side = owner & 1;
    if ((FIELD(uint16_t, ADDR(Place_Card), place * 144 + side * 3396) & 0xfff) == 0)
        return 0;
    if (place >= 5)
        return 0;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;
    if (player != owner) {
        int32_t mark = (int32_t)CALL(Place_FindMark, owner, place, KIND_SOUL_EXCHANGE);
        if (mark < 0)
            return 0;
        if (FIELD(uint8_t, ADDR(Place_LinkValue), mark * 2 + place * 144 + side * 3396) != player)
            return 0;
    }
    return 1;
}
