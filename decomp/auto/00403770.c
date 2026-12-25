#include "../types/duel.h"

/* loads a bust up reaction from a layout file and puts it on the duel field */
static uint32_t Add_BustUpReaction(uint32_t text, uint32_t sound)
{
    uint8_t *self = (uint8_t *)CALL(Mem_Alloc, 0xbc);
    if (!self) return CALL(DuelField_AddOverlay, 0);
    return CALL(DuelField_AddOverlay, CALL(BustUpReaction_Construct, self, text, sound, 1));
}

/* a card change gets a reaction: reaction05 for the player on this screen, reaction04 for the other one */
GAME_FN(0x403770, CDECLCALL, uint32_t, BustUp_OnCardChanged, (uint32_t player, uint32_t card, uint32_t won)) {
    (void)card;
    if (player == !SEATS.viewer) {
        return Add_BustUpReaction(STR(0x5eb578, "bust_up/reaction05.txt"), won != 0 ? 0x1000004f : 0x10000050);
    }
    return Add_BustUpReaction(STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058);
}
