#include "../types/card_album.h"

static __attribute__((noinline)) uint32_t ZeroOf_47f650(uint32_t x) {
    volatile uint32_t t = x;
    return t - x;
}

/* reacts to a click on the trunk screen: switch the filter, turn a page, or show the pointed card */
GAME_FN(0x47f650, THISCALL, uint8_t, CardAlbum_Click, (CardAlbum *self)) {
    if (self->slide != 0)
        return 0;

    if (self->filter != 0 && self->pointed == ALBUM_NEWEST) {
        CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
    }
    if (self->filter == 0 && self->pointed == ALBUM_ALL) {
        CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
    }

    int32_t pointed = self->pointed;
    if (pointed == ALBUM_BACK) {
        (void)CALL(Sound_Play, 0x10000001u, 0);
        return 1;
    }

    if (pointed >= 0 && pointed < 50) {
        uint32_t index = (uint32_t)pointed + (uint32_t)self->page * 50u;
        if ((int32_t)index < 0 || (int32_t)index >= self->count)
            return 0;
        int32_t card = self->cards[index];
        uint16_t *flags = (uint16_t *)(uintptr_t)(ADDR(Trunk_Cards) + (uint32_t)card * 2u);
        if (*(volatile uint8_t *)flags == 0)
            return 0;
        VCALL(&self->card_info, CARDINFO_SET_CARD, card);
        uint16_t bits = *flags;
        if ((bits & 0x4000u) == 0)
            *flags = bits | 0x4000u;
        return 0;
    }

    if (pointed == ALBUM_PREVIOUS) {
        int32_t page = self->page;
        if (page <= 0)
            return 0;
        uint32_t new_page = (uint32_t)(page - 1);
        CALL(CardAlbum_SetPage, self, new_page, 0u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf_47f650(new_page);
        return 0;
    }

    if (pointed == ALBUM_NEXT) {
        int32_t page = self->page;
        if (page >= self->page_count - 1)
            return 0;
        uint32_t new_page = (uint32_t)(page + 1);
        CALL(CardAlbum_SetPage, self, new_page, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf_47f650(new_page);
        return 0;
    }

    return 0;
}
