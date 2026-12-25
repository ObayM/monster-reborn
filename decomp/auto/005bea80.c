#include "../decomp.h"

/* Takes out of one pile of the deck every card that may not stay there: a pile may not hold more
 * copies of a card than the trunk says the player owns, nor a card the current card pack lacks.
 * The pile's copy count of a kept card is counted up. Returns 1 if anything was taken out. */
static uint32_t Deck_FilterPile(uint16_t *pile, uint16_t *count, uint32_t add_mask, uint32_t field_shift, uint32_t field_mask)
{
    uint32_t removed = 0;
    int32_t i = 0;
    uint16_t *slot = pile;
    uint16_t *trunk = &Trunk_Cards;
    if (*count != 0) {
        do {
            uint32_t index = *slot;
            uint32_t entry = CALL(CardPack_GetEntry, index);
            uint32_t pack_mask = CALL(CardPack_GetMaskUpTo);
            uint32_t kept = 0;
            if ((uint16_t)(entry & pack_mask) != 0) {
                if (CALL(Deck_HasRoomForCopy, index) != 0) {
                    uint32_t trunk_entry = trunk[index];
                    if (((trunk_entry >> field_shift) & 3) < (trunk_entry & 0xff)) {
                        uint32_t raised = (((trunk_entry & add_mask) + (1u << field_shift)) ^ trunk_entry);
                        kept = 1;
                        trunk[index] = (uint16_t)((raised & field_mask) ^ trunk_entry);
                    }
                }
            }
            if (!kept) {
                *count = (uint16_t)(*count - 1);
                removed = 1;
                i--;
                *slot = pile[*count];
                slot--;
            }
            i++;
            slot++;
        } while (i < (int32_t)*count);
    }
    return removed;
}

/* Counts the copies of every card anew, then trims the main, fusion and side deck down to what may stay. */
GAME_FN(0x5bea80, CDECLCALL, uint32_t, Deck_RemoveForbidden, (void)) {
    uint32_t removed = 0;
    uint16_t *trunk = &Trunk_Cards;
    do {
        *trunk &= 0xc0ff;
        trunk++;
    } while ((uint32_t)trunk < 0xa54ccc);

    removed |= Deck_FilterPile(&Deck_Main, &Deck_MainCount, 0xff00, 8, 0x300);
    removed |= Deck_FilterPile(&Deck_Fusion, &Deck_FusionCount, 0xf000, 12, 0x3000);
    removed |= Deck_FilterPile(&Deck_Side, &Deck_SideCount, 0xfc00, 10, 0xc00);
    return removed;
}
