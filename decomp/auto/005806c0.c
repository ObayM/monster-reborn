#include "../cards.h"

GAME_FN(0x5806c0, CDECLCALL, int32_t, CanUse_TwoProngedAttack, (uint8_t *card)) {
    if ((int)CALL(Effect_CountTargetsOf, card, OWNER(card)) < 2) return 0;
    return (int)CALL(Effect_CountTargetsOf, card, 1 - OWNER(card)) >= 1 ? 2 : 0;
}
