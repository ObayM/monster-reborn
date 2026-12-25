#include "../types/events.h"

GAME_FN(0x58f830, CDECLCALL, uint32_t, Run_FireFistBear, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t card_id = spot->card.id;
    uint32_t mode = Ask_RunStep;

    if (mode == 0x7e) {
        uint32_t result;
        if (CALL(Card_IsEffectMonster, card_id) != 0)
            result = CALL(Place_DestroyBy, effect, player, place);
        else
            result = CALL(Place_Reveal, player, place, 0);
        return result & 0xffff0000u;
    }
    if (mode == 0x7f) {
        CALL(Event_ShowFlip, player, card_id);
        uint32_t event = EVENT_OF(player, EVENT_WAIT);
        uint32_t result = CALL(Event_Post, event, 0xf, 0, 0);
        return (result & 0xffff0000u) | 0x7e;
    }
    if (mode == 0x80) {
        uint32_t result = CALL(Effect_TargetIsThere, effect, 0, 0);
        if (result != 0 && !spot->face_up && spot->defense) {
            result = CALL(Place_Reveal, player, place, 1);
            return (result & 0xffff0000u) | 0x7f;
        }
        return result & 0xffff0000u;
    }
    return 0;
}
