#include "../types/duel.h"

/* Marie the Fallen One: gain 200 life points for every copy of it in the graveyard */
GAME_FN(0x5a6530, CDECLCALL, uint32_t, Standby_MarieTheFallenOne, (uint32_t player))
{
    if (!CALL(Grave_CountKind, player, KIND_MARIE_THE_FALLEN_ONE)) return 1;

    Player *self = PLAYER_OF(player);
    if (!self->grave_count) return 1;

    Card *grave = self->grave;
    for (uint32_t index = 0; index < self->grave_count; index++) {
        if ((uint16_t)CALL(Card_Kind, grave[index].id) != KIND_MARIE_THE_FALLEN_ONE) continue;
        uint32_t word = grave[index].word;
        if (CALL(Card_IsProhibited, word & 0xfff, Card_Serial(word))) continue;
        word = grave[index].word;
        uint32_t card = CALL(Card_FromKind, KIND_MARIE_THE_FALLEN_ONE);
        CALL(Event_ShowEffectAt, player, PLACE_GRAVE, card, Card_Serial(word));
        CALL(Player_GainLife, player, 200);
    }
    return 1;
}
