#include "../decomp.h"

/* Renders the text at twice the size, shrinks it for smooth edges, and draws it rotated onto the canvas. */
GAME_FN(0x562140, THISCALL, uint32_t, TextImage_DrawDown2x, (uint8_t *self))
{
    uint32_t width, height, canvas_width, canvas_height, width2x, height2x;
    uint32_t old_quality, old_color, old_shadow_color, old_height, old_line_height, old_offset_x, old_offset_y;
    uint32_t text2x[3];
    uint32_t image1x[3];
    uint32_t overlay_words[0x19];
    uint8_t *overlay = (uint8_t *)overlay_words;
    uint32_t self_addr = (uint32_t)self;
    uint32_t font_addr = self_addr + 12u;
    uint32_t vtable, temp;

    CALL(Font_Measure, font_addr, (uint32_t)&width, (uint32_t)&height);
    if (width == 0u || height == 0u) {
        height = 1u;
        width = 1u;
    }

    temp = CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 0x08));
    vtable = FIELD(uint32_t, self, 0x00);
    if ((temp & 0xffu) == 0u) {
        if (CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x68), self_addr, height, width, 0u) != 0u)
            return 1u;
    } else {
        CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x38), self_addr, (uint32_t)&width, (uint32_t)&height);
    }

    old_color = FIELD(uint32_t, self, 0x24);
    old_shadow_color = FIELD(uint32_t, self, 0x28);
    CALL(Font_SetShadowColor, font_addr, 0xffffffffu);
    CALL(Font_SetColor, font_addr, 0x00ffffffu);
    old_quality = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, font_addr, 4u);
    old_height = FIELD(uint32_t, self, 0x30);
    old_line_height = FIELD(uint32_t, self, 0x44);
    CALL(Font_SetHeight, font_addr, old_height * 2u);
    CALL(Font_SetLineHeight, font_addr, old_line_height * 2u);

    CALL(CanvasRef_Construct, (uint32_t)text2x);
    CALL(Canvas_SetUseDib, FIELD(uint32_t, text2x, 0x08), 1u);
    CALL(Font_Measure, font_addr, (uint32_t)&width2x, (uint32_t)&height2x);
    if (width2x == 0u || height2x == 0u) {
        height2x = 1u;
        width2x = 1u;
    }
    if (CALL(Canvas_CreateCleared, FIELD(uint32_t, text2x, 0x08), width2x, height2x) != 0u) {
        CALL(CanvasRef_Destruct, (uint32_t)text2x);
        return 2u;
    }

    temp = CALL(Canvas_GetDC, FIELD(uint32_t, text2x, 0x08));
    CALL(Font_DrawText, font_addr, temp,
         FIELD(uint32_t, self, 0x58) * 2u,
         FIELD(uint32_t, self, 0x5c) * 2u);

    old_offset_x = FIELD(uint32_t, self, 0x50);
    old_offset_y = FIELD(uint32_t, self, 0x54);
    CALL(Font_SetOffset, font_addr, old_offset_y, 0u - old_offset_x);

    CALL(CanvasRef_Construct, (uint32_t)image1x);
    CALL(Canvas_SetUseDib, FIELD(uint32_t, image1x, 0x08), 1u);
    if (CALL(Canvas_CreateCleared, FIELD(uint32_t, image1x, 0x08), width, height) != 0u) {
        CALL(CanvasRef_Destruct, (uint32_t)image1x);
        CALL(CanvasRef_Destruct, (uint32_t)text2x);
        return 2u;
    }

    width2x = (uint32_t)((int32_t)width2x >> 1);
    height2x = (uint32_t)((int32_t)height2x >> 1);
    if ((int32_t)width2x < (int32_t)width)
        width = width2x;
    if ((int32_t)height2x < (int32_t)height)
        height = height2x;

    {
        uint32_t base_color =
            ((old_color >> 16) & 0xffu) + ((old_color & 0xffu) << 16) + (old_color & 0xff00u);
        int32_t row = 0;

        while ((int32_t)height > 0 && row < (int32_t)height) {
            uint32_t out_bounds = CALL(Canvas_GetBounds, FIELD(uint32_t, image1x, 0x08));
            uint32_t out_pixels = CALL(Canvas_GetPixels, FIELD(uint32_t, image1x, 0x08));
            uint32_t out_ptr =
                out_pixels + FIELD(uint32_t, (void *)out_bounds, 0x08) * (uint32_t)row * 4u;

            uint32_t text_bounds = CALL(Canvas_GetBounds, FIELD(uint32_t, text2x, 0x08));
            uint32_t text_pixels = CALL(Canvas_GetPixels, FIELD(uint32_t, text2x, 0x08));
            uint32_t top_ptr =
                text_pixels + FIELD(uint32_t, (void *)text_bounds, 0x08) * (uint32_t)row * 8u;

            uint32_t below_bounds = CALL(Canvas_GetBounds, FIELD(uint32_t, text2x, 0x08));
            uint32_t below_ptr =
                top_ptr + FIELD(uint32_t, (void *)below_bounds, 0x08) * 4u;

            if ((int32_t)width > 0) {
                int32_t col = 0;
                while (col < (int32_t)width) {
                    uint32_t sum = 0u;
                    sum += *(uint32_t *)(below_ptr + 4u) & 0xffu;
                    sum += *(uint32_t *)(top_ptr + 4u) & 0xffu;
                    sum += *(uint32_t *)(below_ptr) & 0xffu;
                    sum += *(uint32_t *)(top_ptr) & 0xffu;
                    *(uint32_t *)out_ptr =
                        ((sum & 0x3fcu) << 22) + base_color;
                    below_ptr += 8u;
                    top_ptr += 8u;
                    out_ptr += 4u;
                    col++;
                }
            }
            row++;
        }
    }

    CALL(Font_SetHeight, font_addr, old_height);
    CALL(Font_SetLineHeight, font_addr, old_line_height);

    if (old_shadow_color != 0xffffffffu) {
        CALL(TextImage_Init, (uint32_t)overlay);
        CALL(String_AssignSub, (uint32_t)(overlay + 0x10), self_addr + 0x10u, 0u,
             String_NoPosition);

        FIELD(uint32_t, overlay, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, overlay, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, overlay, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, overlay, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, overlay, 0x30) = FIELD(uint32_t, self, 0x30);

        CALL(String_AssignSub, (uint32_t)(overlay + 0x34), self_addr + 0x34u, 0u,
             String_NoPosition);

        FIELD(uint32_t, overlay, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, overlay, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t, overlay, 0x4c) = FIELD(uint8_t, self, 0x4c);
        FIELD(uint8_t, overlay, 0x4d) = FIELD(uint8_t, self, 0x4d);
        FIELD(uint32_t, overlay, 0x50) = FIELD(uint32_t, self, 0x50);
        FIELD(uint8_t, overlay, 0x4e) = FIELD(uint8_t, self, 0x4e);
        FIELD(uint32_t, overlay, 0x54) = FIELD(uint32_t, self, 0x54);

        CALL(Font_SetColor, (uint32_t)(overlay + 0x0c), old_shadow_color);
        CALL(Font_SetShadowColor, (uint32_t)(overlay + 0x0c), 0xffffffffu);

        FIELD(uint32_t, overlay, 0x5c) = FIELD(uint32_t, overlay, 0x54);
        FIELD(uint32_t, overlay, 0x58) = FIELD(uint32_t, overlay, 0x50);

        CALL(TextImage_Draw2x, (uint32_t)overlay);

        {
            int32_t row = 0;
            while ((int32_t)height > 0 && row < (int32_t)height) {
                uint32_t image_canvas = FIELD(uint32_t, image1x, 0x08);
                uint32_t dest_bounds = CALL(Canvas_GetBounds, image_canvas);
                uint32_t dest_pixels = CALL(Canvas_GetPixels, image_canvas);
                uint32_t dest_ptr =
                    dest_pixels + FIELD(uint32_t, (void *)dest_bounds, 0x08) * (uint32_t)row * 4u;

                uint32_t overlay_canvas = FIELD(uint32_t, overlay, 0x08);
                uint32_t src_bounds = CALL(Canvas_GetBounds, overlay_canvas);
                uint32_t src_pixels = CALL(Canvas_GetPixels, overlay_canvas);
                uint32_t src_ptr =
                    src_pixels + FIELD(uint32_t, (void *)src_bounds, 0x08) * (uint32_t)row * 4u;

                if ((int32_t)width > 0) {
                    int32_t col = 0;
                    while (col < (int32_t)width) {
                        uint32_t colorA = *(uint32_t *)dest_ptr;
                        uint32_t colorB = *(uint32_t *)src_ptr;
                        uint32_t alphaA = colorA >> 24;
                        uint32_t alphaB = colorB >> 24;

                        int32_t q =
                            ((int32_t)alphaB * (int32_t)(0xffu - alphaA)) / 255;
                        uint32_t sum = (uint32_t)q + alphaA;

                        if (sum != 0u) {
                            if (q == 0) {
                                *(uint32_t *)src_ptr = colorA;
                            } else {
                                uint32_t red_n =
                                    ((colorB & 0xff0000u) * (uint32_t)q) +
                                    ((colorA & 0xff0000u) * alphaA);
                                uint32_t red = (red_n / sum) & 0xff0000u;

                                uint32_t green_n =
                                    ((colorB & 0xff00u) * (uint32_t)q) +
                                    ((colorA & 0xff00u) * alphaA);
                                uint32_t green = (green_n / sum) & 0xff00u;

                                uint32_t blue_n =
                                    ((colorB & 0xffu) * (uint32_t)q) +
                                    ((colorA & 0xffu) * alphaA);
                                uint32_t blue = blue_n / sum;

                                *(uint32_t *)dest_ptr =
                                    red + green + blue + (sum << 24);
                            }
                        }

                        dest_ptr += 4u;
                        src_ptr += 4u;
                        col++;
                    }
                }
                row++;
            }
        }

        FIELD(uint32_t, overlay, 0x00) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, (uint32_t)(overlay + 0x0c));
        CALL(CanvasRef_Destruct, (uint32_t)overlay);
    }

    CALL(Font_SetQuality, font_addr, old_quality);
    CALL(Font_SetColor, font_addr, old_color);
    CALL(Font_SetShadowColor, font_addr, old_shadow_color);

    vtable = FIELD(uint32_t, self, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x38), self_addr,
              (uint32_t)&canvas_width, (uint32_t)&canvas_height);

    {
        int32_t row = 0;
        while ((int32_t)height > 0 && row < (int32_t)height) {
            uint32_t dest_obj = FIELD(uint32_t, self, 0x08);
            uint32_t dest_base = CALL(Canvas_GetPixels, dest_obj);
            uint32_t dest_off = canvas_width - (uint32_t)row;
            uint32_t destp = dest_base + dest_off * 4u - 4u;

            uint32_t src_obj = FIELD(uint32_t, image1x, 0x08);
            uint32_t src_bounds = CALL(Canvas_GetBounds, src_obj);
            uint32_t src_base = CALL(Canvas_GetPixels, src_obj);
            uint32_t srcp =
                src_base + FIELD(uint32_t, (void *)src_bounds, 0x08) * (uint32_t)row * 4u;

            if ((int32_t)width > 0) {
                int32_t col = 0;
                while (col < (int32_t)width) {
                    uint32_t val = *(uint32_t *)srcp;
                    srcp += 4u;
                    *(uint32_t *)destp = val;
                    destp += canvas_width * 4u;
                    col++;
                }
            }
            row++;
        }
    }

    CALL(Font_SetOffset, font_addr, old_offset_x, old_offset_y);

    {
        uint32_t canvas = FIELD(uint32_t, self, 0x08);
        uint32_t canvas_vtable = FIELD(uint32_t, (void *)canvas, 0x00);
        uint32_t changed = CALL_THIS(FIELD(uint32_t, (void *)canvas_vtable, 0x90), canvas);
        *(uint8_t *)changed = 1;
    }

    CALL(CanvasRef_Destruct, (uint32_t)image1x);
    CALL(CanvasRef_Destruct, (uint32_t)text2x);
    return 0u;
}
