#include "../types/summon.h"

/* Starts a special summon of the given card into a free zone; from_place says which pile it came from,
 * index where in that pile it lies */
GAME_FN(0x5ada20, CDECLCALL, uint32_t, Summon_Special,
        (uint32_t player, Card *card, uint32_t face_up, uint32_t defense, uint32_t how, int32_t from_place, uint32_t index)) {
    uint32_t zone = CALL(Field_FindFreeZone, player);
    if ((int32_t)zone < 0) {
        return zone;
    }

    if (from_place == -1) {
        zone = index;
        from_place = 0;
    }

    /* Light of Intervention: monsters always come out face up */
    uint32_t shown;
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) == 0) {
        shown = face_up;
    } else {
        shown = 1;
    }
    shown &= 1;

    uint32_t target = SUMMON.target;
    target &= 0xffffffc0u;
    target ^= (player & 1u);
    target |= (zone & 0x1fu) << 1;
    target &= 0xf1ff003fu;

    uint32_t from = (index << 4) + (uint32_t)from_place;
    from = (from << 6) & 0x3fc0u;
    from ^= target;

    uint32_t old_card = GAME_VAR(uint32_t, ADDR(Summon_Card));
    uint32_t position = (defense & 1u) << 1;
    position |= shown;
    position <<= 14;
    from |= position;

    SUMMON.target = from;

    uint32_t id = card->word;
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (old_card & 0xffff0000u) | (id & 0xfffu);

    CALL(Card_Copy, &SUMMON.copy, card);

    uint16_t state = SUMMON.state;
    SUMMON.state = (state & 0xfff3u) | 0x10u;

    uint16_t how_bits = (uint16_t)(how | HOW_SPECIAL);
    SUMMON.how = how_bits;
    if (from_place == PLACE_GRAVE) {
        SUMMON.how = how_bits | HOW_FROM_GRAVE;
    }

    return CALL(Summon_Start);
}
