#include "../types/duel.h"

/* traps and spells have no defense, the second god card type keeps a fixed one */
GAME_FN(0x402800, CDECLCALL, uint32_t, Card_Defense, (uint32_t card)) {
    uint32_t type = CALL(Card_Type, card) & 0xffff;
    if (type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 4000;
        }
    }
    return (CALL(CardProp_Get, card) & 0x1ff) * 10;
}
