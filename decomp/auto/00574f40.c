#include "../decomp.h"

/* Turns a card over, taking its kind from where the pointer points */
GAME_FN(0x574f40, CDECLCALL, uint32_t, Place_TurnOverBy, (uint16_t *kind, uint32_t player, uint32_t place, uint32_t how)) {
    return CALL(Place_TurnOver, player, place, how, (uint32_t)*kind);
}
