#include "../types/duel.h"

GAME_FN(0x5675c0, CDECLCALL, void, Card_Copy, (Card *dst, Card *src)) {
    dst->word = src->word;
}
