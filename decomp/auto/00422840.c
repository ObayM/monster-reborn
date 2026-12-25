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

/* the caller's frame doubles as scratch: the surface leaves its picture size there, and the quad
 * corners and texture coordinates are built next to it for Surface_DrawPolygon */
static int32_t Frame_Read32(uint8_t *frame, uint32_t offset)
{
    return *(volatile int32_t *)(frame + offset);
}

static void Frame_Write32(uint8_t *frame, uint32_t offset, int32_t value)
{
    *(volatile int32_t *)(frame + offset) = value;
}

/* draws a rotated, scaled sprite and submits the resulting quad to Surface_DrawPolygon */
GAME_FN(0x422840, CDECLCALL, uint32_t, Sprite_DrawRotScaled, (uint32_t ctx, Surface *surface, int32_t x, int32_t y, uint32_t angle, int32_t scale_x, int32_t scale_y, uint32_t extra)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    /* the surface reports its picture width and height into the frame */
    uint32_t vtable = *(volatile uint32_t *)surface;
    uint32_t get_size = *(volatile uint32_t *)(vtable + SURFACE_GET_SIZE);
    CALL_THIS(get_size, surface, frame + 0x10, frame + 0x14);

    if (scale_x == 0 || scale_y == 0)
        return 0;

    uint32_t muldiv = IMPORT(MulDiv);
    int32_t draw_w = (int32_t)CALL_STD(muldiv, (uint32_t)Frame_Read32(frame, 0x10) - 1u, (uint32_t)scale_x, 0x10000u);
    int32_t draw_h = (int32_t)CALL_STD(muldiv, (uint32_t)Frame_Read32(frame, 0x14) - 1u, (uint32_t)scale_y, 0x10000u);
    Frame_Write32(frame, 0x70, draw_h);

    if (draw_w == 0 || draw_h == 0)
        return 0;

    /* the part of the picture to draw, without its last pixel and last row */
    int32_t tex_left = *(volatile int32_t *)((uint8_t *)surface + 0x18);
    int32_t tex_right = *(volatile int32_t *)((uint8_t *)surface + 0x20);
    int32_t tex_top = *(volatile int32_t *)((uint8_t *)surface + 0x1c);
    int32_t tex_bottom = *(volatile int32_t *)((uint8_t *)surface + 0x24);

    Frame_Write32(frame, 0x38, tex_left);
    Frame_Write32(frame, 0x50, tex_left);

    int32_t tex_right_last = (int32_t)((uint32_t)tex_right - 1u);
    Frame_Write32(frame, 0x40, tex_right_last);
    Frame_Write32(frame, 0x48, tex_right_last);

    int32_t cs = Math_Cosines[angle & 0x1ff];
    Frame_Write32(frame, 0x3c, tex_top);

    int32_t sn = Math_Cosines[(angle - 0x80) & 0x1ff];
    Frame_Write32(frame, 0x44, tex_top);

    int32_t tex_bottom_last = (int32_t)((uint32_t)tex_bottom - 1u);
    Frame_Write32(frame, 0x4c, tex_bottom_last);
    Frame_Write32(frame, 0x54, tex_bottom_last);

    /* corner offsets from the sprite centre; one side rounds up so the quad covers every pixel */
    int32_t half_w = draw_w / 2;
    int32_t half_h = draw_h / 2;
    int32_t left = -half_w;
    int32_t top = -half_h;
    int32_t right = (int32_t)((uint32_t)draw_w + 1u) / 2;
    int32_t bottom = (int32_t)((uint32_t)draw_h + 1u) / 2;

    int32_t corner;
    corner = (int32_t)((uint32_t)RotatedX(left, cs, top, sn) + (uint32_t)x);
    Frame_Write32(frame, 0x18, corner);
    corner = (int32_t)((uint32_t)RotatedY(top, cs, left, sn) + (uint32_t)y);
    Frame_Write32(frame, 0x1c, corner);

    corner = (int32_t)((uint32_t)RotatedX(right, cs, top, sn) + (uint32_t)x);
    Frame_Write32(frame, 0x20, corner);
    corner = (int32_t)((uint32_t)RotatedY(top, cs, right, sn) + (uint32_t)y);
    Frame_Write32(frame, 0x24, corner);

    corner = (int32_t)((uint32_t)RotatedX(right, cs, bottom, sn) + (uint32_t)x);
    Frame_Write32(frame, 0x28, corner);
    corner = (int32_t)((uint32_t)RotatedY(bottom, cs, right, sn) + (uint32_t)y);
    Frame_Write32(frame, 0x2c, corner);

    corner = (int32_t)((uint32_t)RotatedX(left, cs, bottom, sn) + (uint32_t)x);
    Frame_Write32(frame, 0x30, corner);
    corner = (int32_t)((uint32_t)RotatedY(bottom, cs, left, sn) + (uint32_t)y);
    Frame_Write32(frame, 0x34, corner);

    return CALL(Surface_DrawPolygon, ctx, surface, frame + 0x38, frame + 0x18, extra, 0u, 4u);
}
