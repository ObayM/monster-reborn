#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"

/* a card flying from one place to another (vtable LinkEffect_Vtable) */
typedef struct LinkEffect {
    ScreenObject base;          /* 0x00 */
    int32_t time;               /* 0x10  to 0xc0 */
    uint32_t card;              /* 0x14  0 when it flies face down */
    uint16_t spot;              /* 0x18 */
    uint16_t other_spot;        /* 0x1a */
    uint32_t card_pictures;     /* 0x1c */
} LinkEffect;

/* guest stack memory, the first word's address goes to the list that fills in the picture number */
typedef struct DrawFrame {
    uint8_t unused_00[0x10];
    volatile uint32_t picture;  /* 0x10 */
    volatile uint32_t size;     /* 0x14 */
    uint32_t unused_18;
    volatile uint32_t end_y;    /* 0x1c */
} DrawFrame;

/* one frame of a card flying from one place to another: it grows out of its start place, flies over
 * turned around for the side it lands on, and a sound plays once it has arrived */
GAME_FN(0x456740, THISCALL, uint32_t, LinkEffect_Draw, (LinkEffect *self, uint32_t target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    /* packed place: player in bit 0, place in bits 1 to 5, index in bits 6 to 13 */
    uint32_t spot = self->other_spot;
    uint64_t end = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    uint32_t end_x = (uint32_t)end;
    frame->end_y = (uint32_t)(end >> 32);

    spot = self->spot;
    uint64_t start = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    uint32_t start_x = (uint32_t)start;
    uint32_t start_y = (uint32_t)(start >> 32);

    int32_t time = self->time;
    uint32_t step = (uint32_t)time - 0x80;
    frame->picture = step;

    /* past the halfway point the size curve runs twice as fast */
    uint32_t entry = (time >= 0x80) ? step * 2 : step;
    frame->size = (uint32_t)(Math_Cosines[entry & 0x1ff] / 256 + 0x100);

    int32_t progress = 0;
    if (time >= 0x80)
        progress = (int32_t)(frame->picture * 4);

    int32_t dx = (int32_t)((end_x - start_x) * (uint32_t)progress) / 256;
    int32_t dy = (int32_t)((frame->end_y - start_y) * (uint32_t)progress) / 256;
    uint32_t x = (uint32_t)dx + start_x;
    uint32_t y = (uint32_t)dy + start_y;

    uint32_t card = self->card;
    Layout *cards = CardArt_FullList;
    void *book = cards->list.ref.obj;
    uint32_t book_vtbl = FIELD(uint32_t, book, 0);
    frame->picture = card;
    CALL_THIS(FIELD(uint32_t, book_vtbl, 0), book, &frame->picture);

    uint32_t picture = frame->picture;
    VCALL(cards, ASSETLIST_USE, picture, -1);

    uint32_t size = frame->size;
    ((uint32_t *)((AssetList *)cards)->age.data)[frame->picture] = 0;

    uint32_t own_spot = self->spot;
    uint32_t seats = Duel_Seats;
    uint32_t angle = ((~seats & 1) ^ (~own_spot & 1)) << 8;
    void *surface = ((OwnedPtr *)cards->list.images.first)[frame->picture].ptr;

    CALL(Sprite_DrawBlendedRotated, target, surface, x, y, angle, size << 6, size << 6, 0x80);

    uint32_t time_now = self->time;
    if (time_now == 0xc0) {
        uint32_t result = CALL(Sound_Play, 0x1000000a, 0);
        self->base.active = 0;
        return result;
    }
    return time_now;
}
