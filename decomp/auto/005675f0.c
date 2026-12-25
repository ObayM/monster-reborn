#include "../types/duel.h"

GAME_FN(0x5675f0, CDECLCALL, uint32_t, Card_IsToon, (uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    return (kind >= KIND_TOON_DARK_MAGICIAN_GIRL && kind <= KIND_TOON_SUMMONED_SKULL) ||
           kind == KIND_BLUE_EYES_TOON_DRAGON;
}
