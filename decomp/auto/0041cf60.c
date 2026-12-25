#include "../types/card_view.h"

/* the pile object of one of a player's piles, selected by place 0xc to 0xf; NULL otherwise */
GAME_FN(0x41cf60, CDECLCALL, uint32_t, CardViews_GetPile, (uint32_t player, uint32_t place)) {
    SideViews *side = &((CardViews *)Duel_CardViews)->side[player];
    switch (place) {
    case 0xc: return (uint32_t)&side->fusion;
    case 0xd: return (uint32_t)&side->deck;
    case 0xe: return (uint32_t)&side->grave;
    case 0xf: return (uint32_t)&side->banished;
    default:  return 0;
    }
}
