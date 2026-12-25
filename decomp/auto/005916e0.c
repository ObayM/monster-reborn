#include "../cards.h"

/* Fusion Gate runs like Polymerization as long as its own card is still in its place */
GAME_FN(0x5916e0, CDECLCALL, uint16_t, Run_FusionGate, (uint8_t *card, uint32_t link)) {
    if ((EFFECT_AT(card) & 0x3000) != 0x1000)
        return CALL(Run_FieldCard, card, link);
    if (ID(PLACE(OWNER(card), EFFECT_AT(card) >> 1 & 0x1f)) != EFFECT_ID(card))
        return 0;
    return CALL(Run_Polymerization, card, link);
}
