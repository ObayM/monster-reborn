/* A DirectDraw surface or a picture in memory, the thing nearly everything is drawn with and on (vtable Surface_Vtable) */
#pragma once
#include "std.h"

/* what the pixels of a surface look like */
enum {
    PIXELS_NONE = 0,
    PIXELS_PALETTE = 2,
    PIXELS_565 = 3,
    PIXELS_555 = 4,
    PIXELS_RGB24 = 5,
    PIXELS_BGR24 = 6,
    PIXELS_RGB32 = 7,
    PIXELS_BGR32 = 8,
    PIXELS_ALPHA565 = 10,
    PIXELS_ALPHA555 = 11,
    PIXELS_RGBA32 = 12,
    PIXELS_BGRA32 = 13,
};

typedef struct Surface {
    uint32_t vtbl;              /* 0x00 */
    uint32_t ddraw;             /* 0x04  IDirectDrawSurface, 0 for a picture in memory */
    uint32_t unknown_08;        /* 0x08  another COM object, released with the surface */
    uint8_t ready;              /* 0x0c  from here to 0x28 is what the blitters are handed */
    uint8_t *pixels;            /* 0x10 */
    int32_t pitch;              /* 0x14 */
    int32_t clip_left;          /* 0x18 */
    int32_t clip_top;           /* 0x1c */
    int32_t clip_right;         /* 0x20 */
    int32_t clip_bottom;        /* 0x24 */
    uint8_t locked;             /* 0x28 */
    uint32_t unknown_2c;        /* 0x2c */
    uint8_t palette_picture;    /* 0x30  loaded while the screen had a palette */
    uint32_t dib;               /* 0x34  HBITMAP */
    uint32_t dc;                /* 0x38  HDC */
    int32_t width;              /* 0x3c */
    int32_t height;             /* 0x40 */
    String file_name;           /* 0x44 */
    uint8_t load_option;        /* 0x54  passed to Surface_Load again when restoring */
    uint8_t key_from_pixel;     /* 0x55 */
    uint32_t key_rgb;           /* 0x58 */
    int32_t key_x;              /* 0x5c */
    int32_t key_y;              /* 0x60 */
    uint32_t key_pixel;         /* 0x64  the transparent color as this surface's pixel */
    uint8_t system_memory;      /* 0x68 */
    uint32_t fill_rgb;          /* 0x6c */
    uint32_t fill_pixel;        /* 0x70 */
    uint32_t format;            /* 0x74  PIXELS_ */
    uint8_t has_alpha;          /* 0x78 */
    uint8_t wants_alpha;        /* 0x79 */
    uint8_t keep_pixels;        /* 0x7a  restore by copying the old pixels over */
    uint8_t owns_pixels;        /* 0x7b */
    uint8_t direct_to_screen;   /* 0x7c */
    uint8_t use_dib;            /* 0x7d */
} Surface;
_Static_assert(sizeof(Surface) == 0x80, "Surface");
_Static_assert(offsetof(Surface, file_name) == 0x44, "Surface.file_name");
_Static_assert(offsetof(Surface, format) == 0x74, "Surface.format");

/* the std::set of every surface there is (Surface_Registry) */
typedef struct SurfaceSet {
    uint8_t alloc;              /* 0x00 */
    uint8_t less;               /* 0x01 */
    uint32_t head;              /* 0x04  tree node */
    uint8_t multi;              /* 0x08 */
    uint32_t count;             /* 0x0c */
} SurfaceSet;
_Static_assert(sizeof(SurfaceSet) == 0x10, "SurfaceSet");

enum {
    SURFACE_DELETE = 0x00,
    SURFACE_COPY_KEYED = 0x08,
    SURFACE_DRAW = 0x0c,
    SURFACE_MOSAIC = 0x30,
    SURFACE_INVERT_RECT = 0x34,
    SURFACE_GET_SIZE = 0x38,
    SURFACE_HAS_FILE = 0x3c,
    SURFACE_HAS_ALPHA = 0x40,
    SURFACE_FILL_RECT = 0x44,
    SURFACE_DRAW_FADED = 0x48,
    SURFACE_DRAW_ALIGNED = 0x50,
    SURFACE_LOAD_AND_REMEMBER = 0x54,
    SURFACE_RELEASE = 0x5c,
    SURFACE_SET_KEY_BYTES = 0x60,
    SURFACE_SET_KEY_FROM_PIXEL = 0x64,
    SURFACE_CREATE_CLEARED = 0x68,
    SURFACE_GET_PIXEL_OPACITY = 0x6c,
    SURFACE_SET_KEY_COLOR = 0x70,
    SURFACE_GET_KEY_PIXEL = 0x74,
    SURFACE_MIX_KEYED = 0x78,
    SURFACE_MIX = 0x7c,
    SURFACE_MIX2_KEYED = 0x80,
    SURFACE_MIX2 = 0x84,
    SURFACE_MIX_OWN_ALPHA = 0x8c,
    SURFACE_MIX_ALPHA = 0x90,
    SURFACE_ALPHA_FROM_BLUE = 0x98,
    SURFACE_ADD_KEYED = 0x9c,
    SURFACE_ADD = 0xa0,
    SURFACE_SUB_KEYED = 0xa4,
    SURFACE_SUB = 0xa8,
    SURFACE_ADD_MIX = 0xac,
    SURFACE_ADD_MIX_KEYED = 0xb0,
    SURFACE_SUB_MIX = 0xb4,
    SURFACE_SUB_MIX_KEYED = 0xb8,
    SURFACE_COPY_COLOR = 0xbc,
    SURFACE_MIX_PATTERN = 0xc4,
    SURFACE_LIGHTEN = 0xc8,
    SURFACE_DARKEN = 0xcc,
    SURFACE_RESTORE = 0xd0,
    SURFACE_ON_RESTORE = 0xd4,
    SURFACE_RESET_KEY_COLOR = 0xd8,
    SURFACE_LOAD = 0xdc,
    SURFACE_CREATE = 0xe0,
};
