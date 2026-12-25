#include "../types/duel.h"

GAME_FN(0x5675d0, CDECLCALL, void, Card_Swap, (Card *a, Card *b)) {
    Card t = *a;
    *a = *b;
    *b = t;
}
