#include "../decomp.h"

/* whether the card at this spot of the selection was picked already */
GAME_FN(0x5afc10, CDECLCALL, uint32_t, Selection_IsTaken, (uint32_t index)) {
    int32_t number = (int32_t)CALL(Selection_GetNumber, index);
    return (uint32_t)(number > 0);
}
