#include "../pictures.h"
#include "../types/surface.h"

/* rounds a 16.16 fixed point product down to a whole number (arithmetic shift) */
static int32_t Asr16(uint32_t value)
{
    return (value & 0x80000000u) ? (int32_t)((value >> 16) | 0xffff0000u) : (int32_t)(value >> 16);
}

/* a corner (px, py) of the quad turned by the sprite's angle; the cosine table holds the sine 90 degrees further on */
static int32_t RotatedX(int32_t px, int32_t cs, int32_t py, int32_t sn)
{
    uint32_t product = (uint32_t)px * (uint32_t)cs - (uint32_t)py * (uint32_t)sn;
    return Asr16(product);
}

static int32_t RotatedY(int32_t py, int32_t cs, int32_t px, int32_t sn)
{
    uint32_t product = (uint32_t)py * (uint32_t)cs + (uint32_t)px * (uint32_t)sn;
    return Asr16(product);
}

typedef struct SpriteFrame {
    uint8_t unknown_00[0x10];
    int32_t width;              /* 0x10  the surface reports its picture size here */
    int32_t height;             /* 0x14 */
    int32_t quad[4][2];         /* 0x18  the corners on screen */
    int32_t picture[4][2];      /* 0x38  the same corners in the picture */
    uint8_t unknown_58[0x18];
    int32_t draw_height;        /* 0x70 */
} SpriteFrame;

/* the frame and the surface are read and written here in exactly the written order */
static int32_t Read32(const void *slot)
{
    return *(const volatile int32_t *)slot;
}

static void Write32(void *slot, int32_t value)
{
    *(volatile int32_t *)slot = value;
}

/* turns the corner (px, py) and moves it to the sprite's centre */
static void PutCorner(int32_t point[2], int32_t px, int32_t py, int32_t cs, int32_t sn, int32_t x, int32_t y)
{
    Write32(&point[0], (int32_t)((uint32_t)RotatedX(px, cs, py, sn) + (uint32_t)x));
    Write32(&point[1], (int32_t)((uint32_t)RotatedY(py, cs, px, sn) + (uint32_t)y));
}

/* draws a rotated, scaled sprite and submits the resulting quad to Surface_DrawPolygon */
GAME_FN(0x422840, CDECLCALL, uint32_t, Sprite_DrawRotScaled, (uint32_t ctx, Surface *surface, int32_t x, int32_t y, uint32_t angle, int32_t scale_x, int32_t scale_y, uint32_t extra)) {
    SpriteFrame *locals = (SpriteFrame *)guest_frame();

    /* the surface reports its picture width and height into the frame */
    uint32_t vtable = *(volatile uint32_t *)surface;
    uint32_t get_size = *(volatile uint32_t *)(vtable + SURFACE_GET_SIZE);
    CALL_THIS(get_size, surface, &locals->width, &locals->height);

    if (scale_x == 0 || scale_y == 0)
        return 0;

    uint32_t muldiv = IMPORT(MulDiv);
    int32_t draw_w = (int32_t)CALL_STD(muldiv, (uint32_t)Read32(&locals->width) - 1u, (uint32_t)scale_x, 0x10000u);
    int32_t draw_h = (int32_t)CALL_STD(muldiv, (uint32_t)Read32(&locals->height) - 1u, (uint32_t)scale_y, 0x10000u);
    Write32(&locals->draw_height, draw_h);

    if (draw_w == 0 || draw_h == 0)
        return 0;

    /* the part of the picture to draw, without its last pixel and last row */
    int32_t tex_left = Read32(&surface->clip_left);
    int32_t tex_right = Read32(&surface->clip_right);
    int32_t tex_top = Read32(&surface->clip_top);
    int32_t tex_bottom = Read32(&surface->clip_bottom);

    Write32(&locals->picture[0][0], tex_left);
    Write32(&locals->picture[3][0], tex_left);

    int32_t tex_right_last = tex_right - 1;
    Write32(&locals->picture[1][0], tex_right_last);
    Write32(&locals->picture[2][0], tex_right_last);

    int32_t cs = Math_Cosines[angle & 0x1ff];
    Write32(&locals->picture[0][1], tex_top);

    int32_t sn = Math_Cosines[(angle - 0x80) & 0x1ff];
    Write32(&locals->picture[1][1], tex_top);

    int32_t tex_bottom_last = tex_bottom - 1;
    Write32(&locals->picture[2][1], tex_bottom_last);
    Write32(&locals->picture[3][1], tex_bottom_last);

    /* corner offsets from the sprite centre; one side rounds up so the quad covers every pixel */
    int32_t half_w = draw_w / 2;
    int32_t half_h = draw_h / 2;
    int32_t left = -half_w;
    int32_t top = -half_h;
    int32_t right = (draw_w + 1) / 2;
    int32_t bottom = (draw_h + 1) / 2;

    PutCorner(locals->quad[0], left, top, cs, sn, x, y);
    PutCorner(locals->quad[1], right, top, cs, sn, x, y);
    PutCorner(locals->quad[2], right, bottom, cs, sn, x, y);
    PutCorner(locals->quad[3], left, bottom, cs, sn, x, y);

    return CALL(Surface_DrawPolygon, ctx, surface, locals->picture, locals->quad, extra, 0u, 4u);
}
