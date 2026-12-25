#include "../types/duel.h"

/* only the face-up ones, only the ones in attack position */
GAME_FN(0x569d90, CDECLCALL, uint32_t, Field_CountMonstersIf, (uint32_t player, int32_t need_face_up, int32_t need_attack)) {
    uint32_t count = 0;
    for (int32_t place = PLACE_MONSTER; place < PLACE_SPELL; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id == 0) continue;
        if (need_face_up != 0 && !spot->face_up) continue;
        if (need_attack != 0 && spot->defense) continue;
        count++;
    }
    return count & 0xffff;
}
