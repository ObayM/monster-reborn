#include "../cards.h"

/* Blind Destruction: wherever it lies face up, roll a die and destroy every face-up monster whose level
 * matches (a level above 6 counts as 6) */
GAME_FN(0x5a5ce0, CDECLCALL, uint32_t, Standby_BlindDestruction, (uint32_t player))
{
    uint32_t any = CALL(Field_CountMonstersIf, 1, 1, 0);
    any += CALL(Field_CountMonstersIf, 0, 1, 0);
    if (!any) return 1;

    for (; ENDING < 5; ENDING_STEP(ENDING + 1)) {
        uint32_t place = ENDING + 5;
        uint32_t id = PLACE_OF(player, place)->card.id;
        if (!CALL(Place_HasActive, player, place, KIND_BLIND_DESTRUCTION)) continue;

        uint32_t thrown = CALL(Rand_Range, 6) + 1;
        uint32_t destroyed = 0;
        CALL(Event_ShowEffect, player, id, place);
        send_message(EVENT_OF(player, EVENT_ROLL_DICE), thrown, place, 0);
        for (uint32_t other = 0; other < 2; other++)
            for (uint32_t spot = 0; spot < 5; spot++) {
                Place *there = PLACE_OF(other, spot);
                if (!there->card.id || !there->face_up) continue;
                uint32_t level = CALL(Card_Level, there->card.id) & 0xffff;
                if ((level > 6 ? 6 : level) == thrown)
                    destroyed |= 1u << (other * 16 + spot);
            }
        CALL(Field_Destroy, player, id, destroyed);
    }
    return 1;
}
