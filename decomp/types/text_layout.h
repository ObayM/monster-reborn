/* Text broken into lines, with the tags <BR> <P> <B> <FONT> (vtable TextLayout_Vtable) */
#pragma once
#include "surface.h"

typedef struct TextStyle {      /* vtable TextStyle_Vtable */
    uint32_t vtbl;              /* 0x00 */
    int32_t width;              /* 0x04  of a line */
    int32_t line_gap;           /* 0x08 */
    int32_t min_line_height;    /* 0x0c */
    int32_t word_gap;           /* 0x10 */
    uint8_t unknown_14[4];      /* 0x14 */
    int32_t base_size;          /* 0x18 */
    int32_t font;               /* 0x1c */
    int32_t size;               /* 0x20 */
    uint32_t color;             /* 0x24 */
    Vector unknown_28;          /* 0x28 */
    Vector unknown_38;          /* 0x38 */
    Vector unknown_48;          /* 0x48 */
    uint8_t bold;               /* 0x58 */
    uint8_t unknown_59[3];      /* 0x59 */
    int32_t align;              /* 0x5c  0 left, 1 center, 2 right */
    int32_t word_align;         /* 0x60  up and down within the line */
    int32_t line_count;         /* 0x64 */
    const char *text;           /* 0x68  where reading has got to */
    uint32_t unknown_6c;        /* 0x6c */
} TextStyle;
_Static_assert(sizeof(TextStyle) == 0x70, "TextStyle");

typedef struct TextLayout {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[8];      /* 0x04 */
    TextStyle start;            /* 0x0c */
    TextStyle current;          /* 0x7c */
    Vector words;               /* 0xec */
    Vector unknown_fc[16];      /* 0xfc */
    Vector unknown_1fc;         /* 0x1fc */
    uint8_t unknown_20c[0x168]; /* 0x20c */
    uint32_t pending_char;      /* 0x374 */
    uint32_t pending_result;    /* 0x378 */
    uint8_t unknown_37c[4];     /* 0x37c */
    uint8_t override_style;     /* 0x380 */
    uint32_t override_color;    /* 0x384 */
    int32_t override_384;       /* 0x388 */
    SharedRef object;           /* 0x38c */
    const char *pushed_text;    /* 0x39c  read before the rest */
    SharedRef strings;          /* 0x3a0 */
    uint8_t vertical;           /* 0x3b0 */
    SharedRef picture;          /* 0x3b4 */
    uint8_t parsing;            /* 0x3c4 */
    uint32_t current_slot;      /* 0x3c8 */
} TextLayout;
_Static_assert(sizeof(TextLayout) == 0x3cc, "TextLayout");
_Static_assert(offsetof(TextLayout, words) == 0xec, "TextLayout.words");
_Static_assert(offsetof(TextLayout, object) == 0x38c, "TextLayout.object");

/* a layout that draws onto its own surface (vtable TextBox_Vtable) */
typedef struct TextBox {
    TextLayout layout;          /* 0x00 */
    Surface surface;            /* 0x3cc */
} TextBox;
_Static_assert(sizeof(TextBox) == 0x44c, "TextBox");

enum {
    TEXTLAYOUT_DELETE = 0x00,
    TEXTLAYOUT_SET_STYLE = 0x04,
    TEXTLAYOUT_ARRANGE_ROWS = 0x0c,
    TEXTLAYOUT_ADD_TEXT = 0x10,
    TEXTLAYOUT_KEEP_CURRENT_STYLE = 0x1c,
    TEXTLAYOUT_GET_WORDS = 0x20,
};
