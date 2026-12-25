#include "../types/summon.h"

/* Asks where to put a special summon and starts it, keeping what was already picked for it */
GAME_FN(0x5adb10, CDECLCALL, void, Summon_SpecialAsk,
        (uint32_t side, uint32_t *card, uint32_t face_up, uint32_t how, int32_t from_place, uint32_t from_index)) {
    int32_t zone = (int32_t)CALL(Field_FindFreeZone, side);
    if (zone >= 0) {
        uint32_t place = (uint32_t)zone;
        if (from_place == -1) {
            from_place = 0;
            place = from_index;
        }

        /* Light of Intervention: nothing may be set face down */
        uint32_t shown = (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) == 0) ? face_up : 1;

        uint32_t target = SUMMON.target & 0xffffffc0;
        target ^= side & 1;
        target |= (place & 0x1f) << 1;
        target &= 0xf1ff003f;

        uint32_t card_word = GAME_VAR(uint32_t, ADDR(Summon_Card)) & 0xffff0000;
        uint32_t from_bits = (((from_index << 4) + (uint32_t)from_place) << 6) & 0x3fc0;
        from_bits ^= target;
        from_bits |= (shown & 1) << 14;
        SUMMON.target = from_bits;

        GAME_VAR(uint32_t, ADDR(Summon_Card)) = (*card & 0xfff) | card_word;
        CALL(Card_Copy, &SUMMON.copy, card);

        SUMMON.state = (SUMMON.state & 0xfff7) | 0x14;

        SUMMON.how = (uint16_t)(how | HOW_SPECIAL);
        if (from_place == PLACE_GRAVE)
            SUMMON.how |= HOW_FROM_GRAVE;

        CALL(Summon_Start);
    }
}
