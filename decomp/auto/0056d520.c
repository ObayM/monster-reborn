#include "../types/duel.h"

/* Aqua Chorus counts only while the monster it is asked for has a namesake on the table */
GAME_FN(0x56d520, CDECLCALL, int32_t, Monster_CountAquaChorus, (uint32_t player, uint32_t place)) {
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_AQUA_CHORUS);
    if (count > 0 && (int32_t)CALL(Field_CountSameName, player, place) > 0)
        return count;
    return 0;
}
