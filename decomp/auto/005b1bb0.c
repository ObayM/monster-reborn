#include "../types/duel.h"

/* 1 when the opponent has a face-up continuous or equip card */
GAME_FN(0x5b1bb0, CDECLCALL, uint32_t, Cpu_WantsCollectedPower, (uint8_t *p))
{
    for (uint32_t place = PLACE_SPELL; place < PLACE_FIELD; place++) {
        uint32_t opponent = 1 - (p[2] & 1);
        Place *there = PLACE_OF(opponent, place);
        uint32_t id = there->card.id;
        if (id && there->face_up && CALL(Card_IsLasting, opponent, place, id)) return 1;
    }
    return 0;
}
