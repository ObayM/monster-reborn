/* The small windows of the deck editor and title screen: question, notice, warning, and the stack they are opened on.
 * All three are Panels of panel.h */
#pragma once
#include "std.h"
#include "panel.h"
#include "duel_list.h"
#include "card_info.h"

/* overwrite the file, or save the replay (vtable QuestionWindow_Vtable) */
typedef struct QuestionWindow {
    Panel panel;                /* 0x000 */
    Button buttons[2];          /* 0x0f0 */
    int32_t chosen;             /* 0x280  the button clicked */
    int32_t kind;               /* 0x284  0 overwrite, 1 replay */
} QuestionWindow;
_Static_assert(sizeof(QuestionWindow) == 0x288, "QuestionWindow");
_Static_assert(offsetof(QuestionWindow, chosen) == 0x280, "QuestionWindow.chosen");

/* what NoticeWindow.kind picks out of NoticeWindow_Kinds */
enum {
    NOTICE_SUCCESS = 0,
    NOTICE_DECK_ERROR = 1,
    NOTICE_SWAP_ERROR = 2,
    NOTICE_15_ERROR = 3,
    NOTICE_BANNED_1 = 4,
    NOTICE_BANNED_2 = 5,
};

/* vtable NoticeWindow_Vtable */
typedef struct NoticeWindow {
    Panel panel;                /* 0x000 */
    Button ok;                  /* 0x0f0 */
    uint8_t unknown_1b8[4];     /* 0x1b8 */
    int32_t kind;               /* 0x1bc  NOTICE_ */
} NoticeWindow;
_Static_assert(sizeof(NoticeWindow) == 0x1c0, "NoticeWindow");
_Static_assert(offsetof(NoticeWindow, kind) == 0x1bc, "NoticeWindow.kind");

/* vtable WarningWindow_Vtable, its scroll bar WarningScrollBar_Vtable */
typedef struct WarningWindow {
    Panel panel;                /* 0x000 */
    ScrollBar scroll;           /* 0x0f0 */
    uint8_t unknown_1e4[4];     /* 0x1e4 */
    Button ok;                  /* 0x1e8 */
    uint8_t unknown_2b0[4];     /* 0x2b0 */
    TextLayoutRef text_layout;  /* 0x2b4 */
    Surface text;               /* 0x2c8 */
} WarningWindow;
_Static_assert(sizeof(WarningWindow) == 0x348, "WarningWindow");
_Static_assert(offsetof(WarningWindow, ok) == 0x1e8, "WarningWindow.ok");
_Static_assert(offsetof(WarningWindow, text) == 0x2c8, "WarningWindow.text");

/* the kinds WindowStack_Open makes */
enum {
    WINDOW_IMPORT = 1,          /* 1, 2, 7 and 8 are a ListScreen */
    WINDOW_EXPORT = 2,
    WINDOW_NOTICE_DECK_ERROR = 3,
    WINDOW_NOTICE_SWAP_ERROR = 4,
    WINDOW_SORT = 5,
    WINDOW_NOTICE_15_ERROR = 6,
    WINDOW_REPLAY_LOAD = 7,
    WINDOW_REPLAY_SAVE = 8,
    WINDOW_REPLAY_QUESTION = 9,
    WINDOW_NOTICE_BANNED_1 = 10,
    WINDOW_NOTICE_BANNED_2 = 11,
};

typedef struct WindowStack {
    uint8_t unknown_00[0x10];   /* 0x00 */
    Vector windows;             /* 0x10  of SharedRef to Panel, the top one last */
} WindowStack;
_Static_assert(sizeof(WindowStack) == 0x20, "WindowStack");
