/* A window that slides open, can be dragged and holds buttons (vtable Panel_Vtable), and the deck editor's sort window */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"
#include "button.h"

/* what Panel.state can be, the odd ones are animating */
enum {
    PANEL_HIDDEN = 0,
    PANEL_OPENING = 1,
    PANEL_OPEN = 2,
    PANEL_SWITCHING = 3,
    PANEL_CLOSED = 4,
    PANEL_CLOSING = 5,
};

typedef struct Panel {
    ScreenObject base;          /* 0x00 */
    Layout pictures;            /* 0x10 */
    uint32_t mouse;             /* 0x9c */
    int32_t x;                  /* 0xa0 */
    int32_t y;                  /* 0xa4 */
    int32_t drag_x;             /* 0xa8  from the mouse to the window while dragging */
    int32_t drag_y;             /* 0xac */
    int32_t return_x;           /* 0xb0  where the pointer goes back to on closing */
    int32_t return_y;           /* 0xb4 */
    uint8_t dragging;           /* 0xb8 */
    int32_t page;               /* 0xbc  also the number of its background picture */
    int32_t progress;           /* 0xc0  of opening or closing, to 0x80 */
    int32_t state;              /* 0xc4  PANEL_ */
    uint8_t unknown_c8;         /* 0xc8 */
    int32_t idle_frames;        /* 0xcc */
    int32_t last_mouse_x;       /* 0xd0 */
    int32_t last_mouse_y;       /* 0xd4 */
    uint8_t unknown_d8;         /* 0xd8 */
    uint8_t unknown_d9;         /* 0xd9 */
    Vector buttons;             /* 0xdc  of SharedRef to Button */
    uint32_t draw_style;        /* 0xec  1 draws it in three parts */
} Panel;
_Static_assert(sizeof(Panel) == 0xf0, "Panel");
_Static_assert(offsetof(Panel, x) == 0xa0, "Panel.x");
_Static_assert(offsetof(Panel, buttons) == 0xdc, "Panel.buttons");

enum {
    PANEL_DELETE = 0x00,
    PANEL_IS_ANIMATING = 0x04,
    PANEL_UPDATE = 0x08,
    PANEL_DRAW = 0x0c,
    PANEL_ON_OPENED = 0x10,
    PANEL_ON_CLOSED = 0x14,
    PANEL_HIT_TEST = 0x18,
};

/* vtable SortPanel_Vtable */
typedef struct SortPanel {
    Panel panel;                /* 0x00 */
    Button buttons[7];          /* 0xf0 */
    int32_t chosen;             /* 0x668  the button clicked, -1 for none */
    int32_t unknown_66c;        /* 0x66c */
} SortPanel;
_Static_assert(sizeof(SortPanel) == 0x670, "SortPanel");
_Static_assert(offsetof(SortPanel, chosen) == 0x668, "SortPanel.chosen");
