#include "../types/duel.h"

/* whether every face-up monster of this player has one of the attributes 3 to 5 */
GAME_FN(0x56a810, CDECLCALL, uint32_t, Field_LetsDrillagoPass, (uint32_t player)) {
    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id == 0 || !spot->face_up)
            continue;
        uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;
        if (attribute < 3 || attribute > 5)
            return 0;
    }
    return 1;
}
