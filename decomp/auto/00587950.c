#include "../cards.h"

/* Ring of Destruction and Offerings to the Doomed, each with its price */
GAME_FN(0x587950, CDECLCALL, uint16_t, Run_DestroyFaceUp, (Effect *effect))
{
    uint32_t place;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &place)) return 0;
    uint32_t target_player = place & 0xff;
    uint32_t target_place = place >> 8 & 0xff;
    Place *target = PLACE_OF(target_player, target_place);
    if (!target->card.id || !target->face_up) return 0;
    uint32_t attack = CALL(Monster_Attack, target_player, target_place);
    switch (KIND(effect->id)) {
    case 0x3ab:
        CALL(Trigger_Hold);
        CALL(Place_DestroyBy, effect, target_player, target_place);
        CALL(Player_TakeDamage, 1 - effect->player, attack);
        send_message(effect->from << 15 | EVENT_LOSE_LIFE, attack, 1, 0);
        CALL(Trigger_Post, TURN_OF, 0x10, target_player << 16 | (attack & 0xffff));
        CALL(Trigger_Release);
        break;
    case 0x5ab:
        CALL(Place_DestroyBy, effect, target_player, target_place);
        CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_SKIP_DRAW, 1);
    }
    return 0;
}
