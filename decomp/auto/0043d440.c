#include "../types/card_pile.h"

/* adds the card to the banished pile and starts the banishing animation for it */
GAME_FN(0x43d440, THISCALL, uint32_t, BanishedPile_PushCard, (Pile *self, uint32_t card, uint32_t unknown)) {
    CALL(Pile_AddCard, self, card, unknown);
    uint32_t effect = CALL(Mem_Alloc, 0xac);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = effect;
    uint32_t overlay = 0;
    if (effect != 0) {
        uint16_t *spot_out = (uint16_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t spot = CALL(CardView_GetSpot, self, spot_out);
        overlay = CALL(BanishEffect_Construct, effect, card, spot);
    }
    uint32_t result = CALL(DuelField_AddOverlay, overlay);
    self->mode = 1;
    self->timer = 0x100;
    return result;
}
