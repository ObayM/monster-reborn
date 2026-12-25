#include "../decomp.h"

/* Draws the text at double size onto a scratch canvas, then shrinks it onto this one so the edges come out smooth. */
GAME_FN(0x561530, THISCALL, uint32_t, TextImage_DrawAcross2x, (uint8_t *self)) {
    int32_t text_width, text_height;
    int32_t small_width, small_height;
    uint32_t old_color2, old_color1, old_quality, old_height, old_line_height;
    uint32_t canvas_ref[3];
    uint32_t copy_words[0x19];
    uint8_t *copy = (uint8_t *)copy_words;
    uint32_t self_vtable;
    uint32_t loaded;
    uint32_t result;
    uint32_t canvas;

    CALL(Font_Measure, self + 0xc, &text_width, &text_height);
    if (text_width == 0 || text_height == 0) {
        text_height = 1;
        text_width = 1;
    }

    canvas = FIELD(uint32_t, self, 0x8);
    loaded = CALL(Canvas_IsLoaded, canvas) & 0xffu;
    self_vtable = FIELD(uint32_t, self, 0x0);
    if (loaded == 0) {
        if (CALL_THIS(*(uint32_t *)(self_vtable + 0x68), self, text_width, text_height, 0) != 0)
            return 1;
    } else {
        CALL_THIS(*(uint32_t *)(self_vtable + 0x38), self, &text_width, &text_height);
    }

    old_color2 = FIELD(uint32_t, self, 0x24);
    old_color1 = FIELD(uint32_t, self, 0x28);
    CALL(Font_SetShadowColor, self + 0xc, 0xffffffffu);
    CALL(Font_SetColor, self + 0xc, 0x00ffffffu);
    old_quality = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, self + 0xc, 4);
    old_height = FIELD(uint32_t, self, 0x30);
    old_line_height = FIELD(uint32_t, self, 0x44);
    CALL(Font_SetHeight, self + 0xc, old_height + old_height);
    CALL(Font_SetLineHeight, self + 0xc, old_line_height + old_line_height);

    CALL(CanvasRef_Construct, canvas_ref);
    CALL(Canvas_SetUseDib, canvas_ref[2], 1);

    CALL(Font_Measure, self + 0xc, &small_width, &small_height);
    if (small_width == 0 || small_height == 0) {
        small_height = 1;
        small_width = 1;
    }
    result = CALL(Canvas_CreateCleared, canvas_ref[2], small_width, small_height);
    if (result != 0) {
        CALL(CanvasRef_Destruct, canvas_ref);
        return 2;
    }

    result = CALL(Canvas_GetDC, canvas_ref[2]);
    {
        uint32_t pos_y = FIELD(uint32_t, self, 0x5c);
        uint32_t pos_x = FIELD(uint32_t, self, 0x58);
        CALL(Font_DrawText, self + 0xc, result, pos_x + pos_x, pos_y + pos_y);
    }

    {
        uint32_t half;
        half = (uint32_t)small_width;
        small_width = (int32_t)((half >> 1) | (half & 0x80000000u));
        half = (uint32_t)small_height;
        small_height = (int32_t)((half >> 1) | (half & 0x80000000u));
    }
    if (small_width < text_width)
        text_width = small_width;
    if (small_height < text_height)
        text_height = small_height;

    {
        uint32_t base_color = ((old_color2 >> 16) & 0xffu)
                            + ((old_color2 & 0xffu) << 16)
                            + (old_color2 & 0xff00u);

        if (text_height > 0) {
            int32_t row;
            for (row = 0; row < text_height; ++row) {
                uint32_t dst_canvas = FIELD(uint32_t, self, 0x8);
                uint32_t dst_bounds = CALL(Canvas_GetBounds, dst_canvas);
                uint32_t dst_base = CALL(Canvas_GetPixels, dst_canvas);
                uint32_t dst_stride = FIELD(uint32_t, (uint8_t *)dst_bounds, 0x8);
                uint32_t src_canvas = canvas_ref[2];
                uint32_t src_bounds = CALL(Canvas_GetBounds, src_canvas);
                uint32_t src_base = CALL(Canvas_GetPixels, src_canvas);
                uint32_t src_stride = FIELD(uint32_t, (uint8_t *)src_bounds, 0x8);
                uint32_t below_canvas = canvas_ref[2];
                uint32_t below_bounds = CALL(Canvas_GetBounds, below_canvas);
                uint32_t next_stride = FIELD(uint32_t, (uint8_t *)below_bounds, 0x8);
                uint32_t dst = dst_base + dst_stride * (uint32_t)row * 4u;
                uint32_t src = src_base + src_stride * (uint32_t)row * 8u;
                uint32_t src_below = src + next_stride * 4u;
                int32_t col;

                for (col = 0; col < text_width; ++col) {
                    uint32_t alpha_sum;
                    alpha_sum = *(uint32_t *)(src_below + 4) & 0xffu;
                    alpha_sum += *(uint32_t *)(src + 4) & 0xffu;
                    alpha_sum += *(uint32_t *)(src_below) & 0xffu;
                    alpha_sum += *(uint32_t *)(src) & 0xffu;
                    *(uint32_t *)dst = ((alpha_sum & 0x3fcu) << 22) + base_color;
                    dst += 4;
                    src += 8;
                    src_below += 8;
                }
            }
        }
    }

    CALL(Font_SetHeight, self + 0xc, old_height);
    CALL(Font_SetLineHeight, self + 0xc, old_line_height);

    if (old_color1 != 0xffffffffu) {
        uint32_t copy_quality, copy_color2, copy_color1, copy_back_color, copy_height;
        uint32_t copy_line_height, copy_weight, copy_offset_x, copy_offset_y;
        uint8_t copy_italic, copy_underline, copy_strikeout;

        CALL(TextImage_Init, copy);

        CALL(String_AssignSub, copy + 0x10, self + 0x10, 0, String_NoPosition);

        copy_quality = FIELD(uint32_t, self, 0x20);
        copy_color1 = FIELD(uint32_t, self, 0x28);
        copy_color2 = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, copy, 0x20) = copy_quality;
        copy_back_color = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, copy, 0x28) = copy_color1;
        FIELD(uint32_t, copy, 0x2c) = copy_back_color;
        FIELD(uint32_t, copy, 0x24) = copy_color2;
        copy_height = FIELD(uint32_t, self, 0x30);
        FIELD(uint32_t, copy, 0x30) = copy_height;
        CALL(String_AssignSub, copy + 0x34, self + 0x34, 0, String_NoPosition);

        copy_line_height = FIELD(uint32_t, self, 0x44);
        copy_weight = FIELD(uint32_t, self, 0x48);
        copy_italic = FIELD(uint8_t, self, 0x4c);
        FIELD(uint32_t, copy, 0x44) = copy_line_height;
        copy_underline = FIELD(uint8_t, self, 0x4d);
        FIELD(uint32_t, copy, 0x48) = copy_weight;
        copy_strikeout = FIELD(uint8_t, self, 0x4e);
        FIELD(uint8_t, copy, 0x4c) = copy_italic;
        copy_offset_x = FIELD(uint32_t, self, 0x50);
        FIELD(uint8_t, copy, 0x4d) = copy_underline;
        copy_offset_y = FIELD(uint32_t, self, 0x54);
        FIELD(uint8_t, copy, 0x4e) = copy_strikeout;
        FIELD(uint32_t, copy, 0x50) = copy_offset_x;
        FIELD(uint32_t, copy, 0x54) = copy_offset_y;

        CALL(Font_SetColor, copy + 0x0c, old_color1);
        CALL(Font_SetShadowColor, copy + 0x0c, 0xffffffffu);

        copy_offset_x = FIELD(uint32_t, copy, 0x50);
        copy_offset_y = FIELD(uint32_t, copy, 0x54);
        FIELD(uint32_t, copy, 0x58) = copy_offset_x;
        FIELD(uint32_t, copy, 0x5c) = copy_offset_y;

        CALL(TextImage_Draw2x, copy);

        if (text_height > 0) {
            int32_t row;
            for (row = 0; row < text_height; ++row) {
                uint32_t dst_canvas = FIELD(uint32_t, self, 0x8);
                uint32_t dst_bounds = CALL(Canvas_GetBounds, dst_canvas);
                uint32_t dst_base = CALL(Canvas_GetPixels, dst_canvas);
                uint32_t dst_stride = FIELD(uint32_t, (uint8_t *)dst_bounds, 0x8);
                uint32_t dst = dst_base + dst_stride * (uint32_t)row * 4u;
                uint32_t src_canvas = FIELD(uint32_t, copy, 0x8);
                uint32_t src_bounds = CALL(Canvas_GetBounds, src_canvas);
                uint32_t src_base = CALL(Canvas_GetPixels, src_canvas);
                uint32_t src_stride = FIELD(uint32_t, (uint8_t *)src_bounds, 0x8);
                uint32_t src = src_base + src_stride * (uint32_t)row * 4u;
                int32_t col;

                for (col = 0; col < text_width; ++col) {
                    uint32_t pixel_a = *(uint32_t *)dst;
                    uint32_t pixel_b = *(uint32_t *)src;
                    uint32_t alpha_a = pixel_a >> 24;
                    uint32_t alpha_b = pixel_b >> 24;
                    uint32_t mix_b = (alpha_b * (255u - alpha_a)) / 255u;
                    uint32_t denom = mix_b + alpha_a;

                    if (denom != 0) {
                        if (mix_b == 0) {
                            *(uint32_t *)src = pixel_a;
                        } else {
                            uint32_t num;
                            uint32_t out = 0;
                            num = ((pixel_b & 0xff0000u) * mix_b) + ((pixel_a & 0xff0000u) * alpha_a);
                            out += (num / denom) & 0xff0000u;
                            num = ((pixel_b & 0xff00u) * mix_b) + ((pixel_a & 0xff00u) * alpha_a);
                            out += (num / denom) & 0xff00u;
                            num = ((pixel_b & 0xffu) * mix_b) + ((pixel_a & 0xffu) * alpha_a);
                            out += num / denom;
                            out += denom << 24;
                            *(uint32_t *)dst = out;
                        }
                    }
                    dst += 4;
                    src += 4;
                }
            }
        }

        FIELD(uint32_t, copy, 0x0) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, copy + 0x0c);
        CALL(CanvasRef_Destruct, copy);
    }

    CALL(Font_SetQuality, self + 0xc, old_quality);
    CALL(Font_SetColor, self + 0xc, old_color2);
    CALL(Font_SetShadowColor, self + 0xc, old_color1);

    canvas = FIELD(uint32_t, self, 0x8);
    {
        uint32_t canvas_vtable = FIELD(uint32_t, (uint8_t *)canvas, 0x0);
        uint32_t drawn_flag = CALL_THIS(*(uint32_t *)(canvas_vtable + 0x90), canvas);
        FIELD(uint8_t, (uint8_t *)drawn_flag, 0x0) = 1;
    }
    CALL(CanvasRef_Destruct, canvas_ref);
    return 0;
}
