#include "../types/duel.h"

/* Lord of D. keeps dragons from being picked as a target */
GAME_FN(0x56c510, CDECLCALL, uint32_t, Place_CanBeTargeted, (uint32_t side, int32_t idx)) {
    Place *place = PLACE_OF(side, idx);
    if (place->card.id == 0)
        return 0;
    if (place->face_up && idx < 5 && CALL(Field_CountActiveBoth, KIND_LORD_OF_D))
        return (int16_t)CALL(Monster_Race, side, idx) != 1;
    return 1;
}
