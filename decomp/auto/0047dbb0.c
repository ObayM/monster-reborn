#include "../types/card_album.h"

/* builds the sorted list of card ids matching the filter mask, counting entries and pages of 50 */
GAME_FN(0x47dbb0, THISCALL, uint32_t, CardAlbum_BuildList, (CardAlbum *self)) {
    uint32_t mask;
    int32_t off = 0;

    if (self->filter == 0) {
        mask = CALL(CardPack_GetMask);
    } else {
        mask = CALL(CardPack_GetMaskUpTo);
    }
    self->count = 0;
    for (int32_t id = 1; id <= 0x45a; id++) {
        if ((CALL(CardPack_GetEntry, id) & mask) & 0xffff) {
            self->count++;
        }
    }
    self->page_count = (self->count + 49) / 50;
    CALL(AutoArray_Allocate, &self->cards_vtbl, self->count);
    self->owned_count = 0;
    for (int32_t id = 1; id <= 0x45a; id++) {
        if ((CALL(CardPack_GetEntry, id) & mask) & 0xffff) {
            uint32_t cards = (uint32_t)self->cards;
            off += 4;
            FIELD(int32_t, cards, off - 4) = id;
            self->owned_count = self->owned_count + (GAME_VAR(uint8_t, ADDR(Trunk_CardFlags) + 2 * (id - 1)) != 0 ? 1 : 0);
        }
    }
    return CALL(Qsort_Sort, self->cards, self->count, 4, AT_Card_CompareOrder);
}
