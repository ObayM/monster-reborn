#include "../types/duel.h"

/* Ceasefire: its two steps, turning the face-down monsters over and then 500 damage per face-up effect monster */
GAME_FN(0x58bf40, CDECLCALL, uint16_t, Run_Ceasefire, (Effect *effect))
{
    if (effect->negated)
        return 0;

    switch (Ask_RunStep) {
    case KIND_KING_OF_THE_BEASTS: {
        uint32_t count = 0;
        for (uint32_t player = 0; player < 2; player++) {
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Place *spot = PLACE_OF(player, place);
                if (spot->card.id != 0 && spot->face_up && CALL(Card_IsEffectMonster, spot->card.id))
                    count++;
            }
        }
        if (count > 0)
            CALL(Player_TakeDamage, 1 - effect->player, count * 500);
        return 0;
    }
    case KIND_ASSAULT_MERCENARY:
        for (uint32_t round = 0; round < 2; round++) {
            uint32_t player = round == 0 ? 1 - effect->player : effect->player;
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Place *spot = PLACE_OF(player, place);
                if (spot->card.id != 0 && !spot->face_up && spot->defense)
                    CALL(Place_TurnOverBy, effect, player, place, 0);
            }
        }
        return KIND_KING_OF_THE_BEASTS;
    default:
        return 0;
    }
}
