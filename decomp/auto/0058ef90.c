#include "../types/events.h"

/* returns the monster it was used on to the deck, then its owner draws cards */
GAME_FN(0x58ef90, CDECLCALL, uint16_t, Run_MonsterRecovery, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    switch (state & 0xff) {
    case 0x80: {
        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;
        uint32_t target = CALL(Effect_GetTarget, effect, 0);
        uint32_t target_player = target & 0xff;
        uint32_t target_place = target >> 8 & 0xff;

        if (CALL(Effect_GetsPastBigShieldGardna, effect, target_player, target_place) == 0 ||
            CALL(Place_ReturnToDeckBy, effect, target_player, target_place) == 0)
            return 0;
        Ask_CostStep &= 0xff00;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = PLAYER_OF(effect->player)->hand_count << 8 | Ask_RunStep;
        return 0x7f;
    }
    case 0x7f: {
        uint32_t player = effect->player;

        if (PLAYER_OF(player)->hand_count == 0)
            return 0x7e;
        if (PLAYER_OF(player)->hand[0].owner != player)
            Ask_CostStep = (Ask_CostStep & 0xff01) | 1;
        CALL(Hand_ToDeck, effect->player, 0, 1);
        return 0x7f;
    }
    case 0x7e:
        CALL(Event_Post, EVENT_OF(effect->player, 0x60), 1, 0, 0);
        if ((Ask_CostStep & 0xff) != 0)
            CALL(Event_Post, EVENT_OF(effect->player ^ 1, 0x60), 1, 0, 0);
        return 0x7d;
    case 0x7d:
        CALL(Player_Draw, effect->player, state >> 8);
        return 0x7c;
    }
    return 0;
}
