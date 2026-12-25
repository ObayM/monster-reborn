/* The window that lists deck or replay files to load or save, with a name box (vtable ListScreen_Vtable) */
#pragma once
#include "std.h"
#include "panel.h"
#include "surface.h"
#include "text_input.h"
#include "card_info.h"

enum {
    LIST_SCREEN_IMPORT = 0,
    LIST_SCREEN_EXPORT = 1,
    LIST_SCREEN_OVERWRITE = 2,
    LIST_SCREEN_REPLAY_LOAD = 3,
    LIST_SCREEN_REPLAY_SAVE = 4,
    LIST_SCREEN_REPLAY_LOAD_ALL = 5,    /* every file but hidden ones, not only replays by name */
};

typedef struct ListScreen {
    Panel panel;                /* 0x000 */
    uint8_t scroll[0xf0];       /* 0x0f0  ListScrollBar, a ScrollBar without the style */
    Surface sheet;              /* 0x1e0 */
    int32_t kind;               /* 0x260  LIST_SCREEN_ */
    int32_t state;              /* 0x264  what the answer is waiting for */
    int32_t chosen_row;         /* 0x268 */
    int32_t left;               /* 0x26c */
    int32_t top;                /* 0x270 */
    Vector widths;              /* 0x274  of each name as drawn */
    int32_t held_frames;        /* 0x284  of an arrow key */
    String folder;              /* 0x288 */
    String unknown_298;         /* 0x298 */
    TextInput name;             /* 0x2a8  the file name typed or picked */
    Vector names;               /* 0xdc4  of SharedRef to String */
    SharedRef style;            /* 0xdd4  of the text layout */
    SharedRef unknown_de4;      /* 0xde4 */
    Button ok;                  /* 0xdf4 */
    Button cancel;              /* 0xebc */
    TextLayoutRef list_text;    /* 0xf84 */
    TextLayoutRef unknown_f98;  /* 0xf98 */
    uint8_t unknown_fac[8];     /* 0xfac */
    SharedRef question;         /* 0xfb4  to QuestionWindow */
    SharedRef notice;           /* 0xfc4  to NoticeWindow */
    SharedRef warning;          /* 0xfd4  to WarningWindow */
    uint32_t unknown_fe4;       /* 0xfe4 */
    int32_t focus;              /* 0xfe8  0 list, 1 name box, 2 and 3 the buttons */
} ListScreen;
_Static_assert(sizeof(ListScreen) == 0xfec, "ListScreen");
_Static_assert(offsetof(ListScreen, name) == 0x2a8, "ListScreen.name");
_Static_assert(offsetof(ListScreen, names) == 0xdc4, "ListScreen.names");
_Static_assert(offsetof(ListScreen, ok) == 0xdf4, "ListScreen.ok");
