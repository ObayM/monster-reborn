#include "../pictures.h"

static int32_t div256_trunc(int32_t v) {
    return v / 256;
}

/* one frame of a card flying from one place to another: it grows out of its start place, flies over
 * turned around for the side it lands on, and a sound plays once it has arrived */
GAME_FN(0x456740, THISCALL, uint32_t, LinkEffect_Draw, (uint8_t *self, uint32_t arg)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    /* these slots live in the caller's frame: the virtual call below takes the picture slot by
     * address and fills it in with the picture it picked */
    volatile uint32_t *slot_picture = (volatile uint32_t *)(fr + 0x10);
    volatile uint32_t *slot_size = (volatile uint32_t *)(fr + 0x14);
    volatile uint32_t *slot_end_y = (volatile uint32_t *)(fr + 0x1c);

    /* packed place: player in bit 0, place in bits 1 to 5, index in bits 6 to 13 */
    uint32_t spot = *(uint16_t *)(self + 0x1a);
    uint64_t r1 = CALL64(Place_GetScreenPos, spot & 1u, (spot >> 1) & 0x1fu, (spot >> 6) & 0xffu);
    uint32_t end_x = (uint32_t)r1;
    *slot_end_y = (uint32_t)(r1 >> 32);

    spot = *(uint16_t *)(self + 0x18);
    uint64_t r2 = CALL64(Place_GetScreenPos, spot & 1u, (spot >> 1) & 0x1fu, (spot >> 6) & 0xffu);
    uint32_t start_x = (uint32_t)r2;
    uint32_t start_y = (uint32_t)(r2 >> 32);

    int32_t progress = *(int32_t *)(self + 0x10);
    uint32_t step = (uint32_t)progress - 0x80u;
    *slot_picture = step;

    /* past the halfway point the flight direction flips over, so does the size curve */
    uint32_t entry = (progress >= 0x80) ? (step * 2u) : step;
    entry &= 0x1ffu;
    int32_t cosine = Math_Cosines[entry];
    *slot_size = (uint32_t)(div256_trunc(cosine) + 0x100);

    int32_t scale = 0;
    if (progress >= 0x80) {
        scale = (int32_t)(*slot_picture * 4u);
    }

    int32_t dx = div256_trunc((int32_t)((end_x - start_x) * (uint32_t)scale));
    int32_t dy = div256_trunc((int32_t)((*slot_end_y - start_y) * (uint32_t)scale));
    uint32_t x = (uint32_t)dx + start_x;
    uint32_t y = (uint32_t)dy + start_y;

    uint32_t card_id = *(uint32_t *)(self + 0x14);
    uint8_t *cards = (uint8_t *)(uint32_t)CardArt_FullList;

    uint32_t book = FIELD(uint32_t, cards, 0x50);
    uint32_t book_vtbl = *(uint32_t *)book;
    *slot_picture = card_id;

    CALL_THIS(*(uint32_t *)book_vtbl, (uint8_t *)book, (uint32_t)(fr + 0x10));

    uint32_t picture = *slot_picture;
    uint32_t cards_vtbl = *(uint32_t *)cards;
    CALL_THIS(*(uint32_t *)(cards_vtbl + 8), cards, picture, 0xffffffffu);

    uint32_t size = *slot_size;
    uint32_t marks = FIELD(uint32_t, cards, 0x28);
    uint32_t picture_index = *slot_picture;
    *(uint32_t *)(marks + picture_index * 4u) = 0;

    uint32_t start_spot = *(uint16_t *)(self + 0x18);
    uint32_t seats = Duel_Seats;
    uint32_t angle = (((~seats) & 1u) ^ ((~start_spot) & 1u)) << 8;
    uint32_t surfaces = FIELD(uint32_t, cards, 0x60);
    uint32_t surface_index = *slot_picture;
    uint32_t surface = *(uint32_t *)(surfaces + surface_index * 8u + 4u);

    CALL(Sprite_DrawBlendedRotated, arg, surface, x, y, angle, size << 6, size << 6, 0x80u);

    uint32_t progress_now = *(uint32_t *)(self + 0x10);
    if (progress_now == 0xc0u) {
        uint32_t result = CALL(Sound_Play, 0x1000000au, 0);
        FIELD(uint8_t, self, 0x04) = 0;
        return result;
    }
    return progress_now;
}
