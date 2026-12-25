/* A picture file opened as a bitmap, through OLE, or by a Susie plug-in (vtable Picture_Vtable) */
#pragma once
#include "std.h"

typedef struct Picture {
    uint32_t vtbl;              /* 0x00 */
    uint32_t bmp;               /* 0x04  a .bmp held in memory */
    uint32_t bmp_info;          /* 0x08  its BITMAPINFOHEADER */
    uint32_t bmp_bits;          /* 0x0c */
    uint32_t ole;               /* 0x10  IPicture */
    uint32_t module;            /* 0x14  the plug-in's HMODULE */
    uint32_t is_supported;      /* 0x18  plug-in entry points */
    uint32_t get_info;          /* 0x1c */
    uint32_t get_picture;       /* 0x20 */
    uint32_t file;              /* 0x24  the open file the plug-in reads */
    uint32_t bits_handle;       /* 0x28  LocalAlloc'd by the plug-in */
    uint32_t info_handle;       /* 0x2c */
} Picture;
_Static_assert(sizeof(Picture) == 0x30, "Picture");
_Static_assert(offsetof(Picture, ole) == 0x10, "Picture.ole");
_Static_assert(offsetof(Picture, file) == 0x24, "Picture.file");

enum {
    PICTURE_LOAD = 0x00,
    PICTURE_GET_SIZE = 0x04,
    PICTURE_DRAW_TO_DC = 0x08,
    PICTURE_TO_32BIT = 0x0c,
    PICTURE_RELEASE = 0x10,
    PICTURE_GET_PALETTE = 0x14,
    PICTURE_DELETE = 0x18,
    PICTURE_LOAD_BMP = 0x1c,
    PICTURE_LOAD_OLE = 0x20,
    PICTURE_LOAD_PLUGIN = 0x24,
    PICTURE_FREE_BITMAP = 0x28,
};
