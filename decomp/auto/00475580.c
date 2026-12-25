#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../pixels.h"
#include "../types/screen_object.h"
#include "../types/surface.h"

/* the "new" badge, only what is used here is known */
typedef struct Badge {
    ScreenObject base;       /* 0x00 */
    SharedRef ref;           /* 0x10  deleted once the animation is over */
    Layout *pictures;        /* 0x20 */
    uint8_t unknown_24[4];   /* 0x24 */
    uint32_t state;          /* 0x28 */
    int32_t picture_index;   /* 0x2c */
    uint32_t frame_index;    /* 0x30  current frame in the strip */
    uint8_t unknown_34[0x0c];
    uint32_t speed;          /* 0x40  0 while the badge sits still */
    int32_t pos;             /* 0x44 */
    uint8_t unknown_48[0x80];
    uint8_t keyed;           /* 0xc8  picks the draw call when opaque */
    uint8_t unknown_c9[3];
    int32_t frame_width;     /* 0xcc */
    uint32_t frame_height;   /* 0xd0 */
    int32_t x;               /* 0xd4 */
    int32_t y;               /* 0xd8 */
} Badge;

/* the slots of our own frame the picture calls use */
typedef struct DrawFrame {
    uint8_t unused[0x0c];
    int32_t picture_index;   /* 0x0c */
    struct rect part;        /* 0x10 */
} DrawFrame;

/* what picture() of pictures.h does up to the read. No block around it, so the stack is used as in the original */
#define LOAD_PICTURE(pictures, number, index) \
    VCALL((pictures)->list.ref.obj, 0, number); \
    index = *(number); \
    VCALL(pictures, ASSETLIST_USE, index, -1); \
    ((int32_t *)((AssetList *)(pictures))->age.data)[*(number)] = 0
#define LOADED_PICTURE(pictures, number) (uint32_t)((OwnedPtr *)(pictures)->list.images.first)[*(number)].ptr

/* arithmetic shifts, with the sign bits put back by hand */
static int32_t ShiftRight6(int32_t value)
{
    uint32_t shifted = (uint32_t)value >> 6;
    if (value < 0)
        shifted |= 0xfc000000u;
    return (int32_t)shifted;
}

static int32_t ShiftRight8(int32_t value)
{
    uint32_t shifted = (uint32_t)value >> 8;
    if (value < 0)
        shifted |= 0xff000000u;
    return (int32_t)shifted;
}

/* draws the badge's current frame, fading it near the ends of its travel, then moves it on */
GAME_FN(0x475580, THISCALL, void, NewBadge_Draw, (Badge *self, Surface *target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    uint32_t frame_index = self->frame_index;
    frame->part.right = self->frame_width;
    uint32_t frame_height = self->frame_height;
    frame->part.left = 0;
    frame->part.top = frame_height * frame_index;
    frame->part.bottom = (frame_index + 1) * frame_height;

    int32_t alpha = 0xff;
    int32_t pos = self->pos;
    if (pos < 0x40) {
        uint32_t angle = (uint32_t)pos << 7;
        if (angle & 0x80000000u)
            angle += 0x3f;
        alpha = ShiftRight8(EASE(ShiftRight6(angle) - 0x80));
    } else if (pos >= 0xc0) {
        uint32_t angle = (uint32_t)(pos - 0xc0) << 7;
        if (angle & 0x80000000u)
            angle += 0x3f;
        alpha = ShiftRight8(EASE(ShiftRight6(angle)));
    }

    int32_t index;
    Layout *pictures = self->pictures;
    frame->picture_index = self->picture_index;
    LOAD_PICTURE(pictures, &frame->picture_index, index);
    uint32_t sprite = LOADED_PICTURE(pictures, &frame->picture_index);
    uint32_t has_alpha = VCALL(sprite, SURFACE_HAS_ALPHA);

    int opaque = 0;
    uint8_t keyed = 0;
    if ((uint8_t)has_alpha == 0 && self->speed == 0) {
        opaque = 1;
        keyed = self->keyed;
    }

    pictures = self->pictures;
    frame->picture_index = self->picture_index;
    LOAD_PICTURE(pictures, &frame->picture_index, index);
    int32_t y = self->y;
    int32_t x = self->x;
    sprite = LOADED_PICTURE(pictures, &frame->picture_index);
    if (!opaque)
        VCALL(target, SURFACE_DRAW_FADED, sprite, x, y, alpha, &frame->part, 0, 0);
    else if (keyed != 0)
        VCALL(target, SURFACE_COPY_KEYED, sprite, x, y, &frame->part, 0, 0);
    else
        VCALL(target, SURFACE_DRAW, sprite, x, y, &frame->part, 0, 0);

    /* the signed remainder by 256, written out */
    uint32_t next_pos = (self->speed + (uint32_t)self->pos) & 0x800000ffu;
    if ((int32_t)next_pos < 0)
        next_pos = ((next_pos - 1) | 0xffffff00u) + 1;
    self->pos = (int32_t)next_pos;

    if (self->state == 2) {
        SharedRef *node = self->ref.prev;
        if (node != NULL) {
            for (;;) {
                SharedRef *next = node->prev;
                node->next = NULL;
                node->prev = NULL;
                if (node == &self->ref || next == NULL)
                    break;
                node = next;
            }
        }
        void *object = self->ref.obj;
        if (object != NULL)
            VCALL(object, 0, 1);
    }
}
