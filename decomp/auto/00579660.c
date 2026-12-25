#include "../decomp.h"

GAME_FN(0x579660, CDECLCALL, uint32_t, Deck_DestroyCard, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t uVar1 = CALL(Card_At, param_1, 0xd, param_2);
    return CALL(Pile_DestroyCard, param_1, 0xd, param_2, uVar1, param_3);
}
