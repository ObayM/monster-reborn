#include "../types/asset_list.h"
#include "../types/janken.h"
#include "../pictures.h"
#include "../types/surface.h"

/* this function's stack frame, as far as the picture numbers and what is kept between calls go */
typedef struct DrawFrame {
    uint8_t unknown_00[0x10];
    uint32_t chosen;            /* 0x10 */
    uint32_t turn;              /* 0x14 */
    uint32_t unknown_18;
    int32_t top;                /* 0x1c */
    uint32_t hand;              /* 0x20 */
    uint8_t unknown_24[8];
    uint32_t mark;              /* 0x2c */
} DrawFrame;

/* has picture *number loaded and marks it as just used, its number ends up in i. Uses the locals pictures and i.
 * A macro, to keep the frame as it was */
#define USE_PICTURE(number) \
    (VCALL(pictures->list.ref.obj, 0, number), \
     i = *(number), \
     VCALL(pictures, ASSETLIST_USE, i, 0xffffffff), \
     i = *(number), \
     FIELD(int32_t *, pictures, 0x28)[i] = 0)
#define PICTURE(i) ((uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr)

/* draws one side's two hands, turned sideways, and under them the mark of who goes first */
GAME_FN(0x45ffa0, THISCALL, void, Janken_DrawTurnFrame,
    (Janken *self, uint32_t *target, uint32_t seat, int32_t x, int32_t y, int32_t alpha)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();
    Layout *pictures = &self->pictures;
    uint32_t i;

    frame->chosen = self->turn_choice < 0 ? 0xffffffff : (uint32_t)self->turn_choice ^ Duel_SetupSeat;

    if (!(self->state == 5 && self->timer < 0x80)) {
        frame->turn = ((y + 600) / 2) % 6;

        frame->top = seat != 0 ? self->lower_top : self->upper_top;
        frame->hand = frame->turn + 0x21;
        USE_PICTURE(&frame->hand);
        int32_t top = frame->top;
        uint32_t picture = PICTURE(i);
        CALL(Sprite_DrawRotated, target, picture, x, top, 0x5a, 0x10000);

        frame->top = seat != 0 ? self->lower_top : self->upper_top;
        frame->hand = 0x26 - frame->turn;
        USE_PICTURE(&frame->hand);
        top = frame->top;
        picture = PICTURE(i);
        CALL(Sprite_DrawRotated, target, picture, x + 0x15e, top, 0x5a, 0x10000);
    }

    if (alpha >= 0x100) {
        frame->mark = (frame->chosen == seat) + (seat != 0 ? 2 : 0) + 0x1d;
        USE_PICTURE(&frame->mark);
        uint32_t picture = PICTURE(i);
        VCALL(target, SURFACE_DRAW, picture, x + 0x32, y, 0, 0, 0);
    } else if (alpha >= 0) {
        frame->hand = (frame->chosen == seat) + (seat != 0 ? 2 : 0) + 0x1d;
        USE_PICTURE(&frame->hand);
        uint32_t picture = PICTURE(i);
        VCALL(target, 0x18, picture, x + 0x32, y, alpha, 0, 0, 0);
    }
}
