/* A 32-bit picture in memory drawn by the processor (0xb0 bytes), and the Surface-like holder of one */
#pragma once
#include "asset_list.h"

/* the plain vtable is Canvas_VtablePlain, the two processor specific ones have the same slots */
typedef struct Canvas {
    uint32_t vtbl;              /* 0x00 */
    void *memory;               /* 0x04  what was allocated, 0 for a DIB */
    uint32_t *pixels;           /* 0x08 */
    int32_t clip_left;          /* 0x0c  Canvas_GetBounds points here, right and bottom are the size */
    int32_t clip_top;           /* 0x10 */
    int32_t clip_right;         /* 0x14 */
    int32_t clip_bottom;        /* 0x18 */
    OwnedArray rows;            /* 0x1c  a pointer to each row */
    int32_t pitch;              /* 0x28  bytes */
    uint8_t ready;              /* 0x2c */
    uint32_t *locked_pixels;    /* 0x30 */
    int32_t locked_pitch;       /* 0x34 */
    int32_t locked_rect[4];     /* 0x38 */
    uint8_t unknown_48;         /* 0x48 */
    uint32_t unknown_4c;        /* 0x4c */
    uint32_t key_color;         /* 0x50 */
    uint32_t fill_color;        /* 0x54 */
    uint8_t use_dib;            /* 0x58 */
    uint32_t bitmap;            /* 0x5c  HBITMAP */
    uint32_t dc;                /* 0x60 */
    uint8_t loaded;             /* 0x64 */
    /* the rest is scratch for the blit in progress, on the canvas being drawn to */
    int32_t src_left;           /* 0x68 */
    int32_t src_top;            /* 0x6c */
    int32_t src_right;          /* 0x70 */
    int32_t src_bottom;         /* 0x74 */
    int32_t dst_left;           /* 0x78 */
    int32_t dst_top;            /* 0x7c */
    int32_t dst_right;          /* 0x80 */
    int32_t dst_bottom;         /* 0x84 */
    uint8_t unknown_88;         /* 0x88 */
    uint8_t unscaled;           /* 0x89 */
    int32_t x_error;            /* 0x8c  stretching steps */
    uint32_t x_add;             /* 0x90 */
    uint32_t x_wrap;            /* 0x94 */
    int32_t x_step;             /* 0x98 */
    int32_t y_error;            /* 0x9c */
    uint32_t y_add;             /* 0xa0 */
    uint32_t y_wrap;            /* 0xa4 */
    int32_t y_step;             /* 0xa8 */
    uint8_t unknown_ac;         /* 0xac */
    uint8_t has_alpha;          /* 0xad */
} Canvas;
_Static_assert(sizeof(Canvas) == 0xb0, "Canvas");
_Static_assert(offsetof(Canvas, key_color) == 0x50, "Canvas.key_color");
_Static_assert(offsetof(Canvas, src_left) == 0x68, "Canvas.src_left");
_Static_assert(offsetof(Canvas, has_alpha) == 0xad, "Canvas.has_alpha");

/* vtable CanvasRef_Vtable. Its virtual functions take the SURFACE_ slots of surface.h, and the blitters
 * are handed the CanvasRef of the source, not its Canvas */
typedef struct CanvasRef {
    uint32_t vtbl;              /* 0x00 */
    uint8_t owns;               /* 0x04 */
    Canvas *canvas;             /* 0x08 */
} CanvasRef;
_Static_assert(sizeof(CanvasRef) == 0x0c, "CanvasRef");

enum {
    CANVAS_LOAD = 0x00,
    CANVAS_DRAW_KEYED = 0x04,
    CANVAS_DRAW = 0x08,
    CANVAS_DRAW_HALF_KEYED = 0x0c,
    CANVAS_DRAW_HALF = 0x10,
    CANVAS_DRAW_MIX_KEYED = 0x14,
    CANVAS_DRAW_MIX = 0x18,
    CANVAS_DRAW_ADD_KEYED = 0x1c,
    CANVAS_DRAW_ADD = 0x20,
    CANVAS_DRAW_SUB_KEYED = 0x24,
    CANVAS_DRAW_SUB = 0x28,
    CANVAS_DRAW_RGB_KEYED = 0x2c,
    CANVAS_DRAW_RGB = 0x30,
    CANVAS_DRAW_ALPHA_MIX = 0x34,
    CANVAS_DRAW_ALPHA = 0x38,
    CANVAS_DRAW_KEEP_ALPHA_KEYED = 0x3c,
    CANVAS_DRAW_KEEP_ALPHA = 0x40,
    CANVAS_FLIP_KEYED = 0x44,       /* the mirrored ones repeat the list above, 0x40 further on */
    CANVAS_FLIP_KEEP_ALPHA = 0x80,
    CANVAS_DRAW_FADED = 0x84,
    CANVAS_DRAW_AUTO = 0x88,
    CANVAS_HAS_ALPHA = 0x8c,
    CANVAS_ALPHA_FROM_MASK = 0x94,
    CANVAS_COPY_SCALED_ALPHA = 0x98,
    CANVAS_QUAD_KEYED = 0x9c,
    CANVAS_QUAD = 0xa8,
    CANVAS_ROTATED_KEYED = 0xb4,
    CANVAS_ROTATED = 0xb8,
    CANVAS_DISTORTED = 0xc0,
    CANVAS_ADD_COLOR_RECT = 0xc4,
    CANVAS_SUB_COLOR_RECT = 0xc8,
    CANVAS_BLUR = 0xcc,
    CANVAS_MOSAIC = 0xd0,
    CANVAS_INVERT_RECT = 0xd4,
    CANVAS_SCALE_COLORS = 0xd8,
    CANVAS_SCALE_ALPHA = 0xdc,
    CANVAS_INVERT_ALPHA = 0xe0,
    CANVAS_GET_OPACITY = 0xe4,
    CANVAS_DELETE = 0xe8,
};
