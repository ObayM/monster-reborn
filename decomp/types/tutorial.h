/* The tutorial (its menu and its layer over the duel), the speech balloons and the chat that uses them */
#pragma once
#include "image_list.h"
#include "screen_object.h"
#include "screen.h"

typedef struct Balloon {        /* vtable Balloon_Vtable, SCREEN_OBJECT_ slots */
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0xc];    /* 0x04 */
    uint8_t active;             /* 0x10 */
    uint8_t option_11;          /* 0x11  skips one of the checks before it may close */
    int32_t cursor_frame;       /* 0x14  0 to 35 */
    Layout pictures;            /* 0x18  tutorial/popup.txt */
    uint8_t text_layout[0x14];  /* 0xa4  a vtable and a SharedRef */
    int32_t x;                  /* 0xb8 */
    int32_t y;                  /* 0xbc */
    uint32_t unknown_c0;        /* 0xc0 */
} Balloon;
_Static_assert(sizeof(Balloon) == 0xc4, "Balloon");
_Static_assert(offsetof(Balloon, x) == 0xb8, "Balloon.x");

/* the character who talks, sliding in from one side (vtable TutorialBustUp_Vtable) */
typedef struct TutorialBustUp {
    ScreenObject object;        /* 0x00 */
    int32_t side;               /* 0x10  0 left, 1 right */
    int32_t slide;              /* 0x14  0 to 0x100 */
    uint8_t shown;              /* 0x18  which way slide moves */
    uint32_t frame;             /* 0x1c  0 to 255 */
    uint32_t blink_time;        /* 0x20  back to 0 at random */
    uint32_t unknown_24;        /* 0x24 */
    Layout pictures;            /* 0x28  tutorial/bustup_l.txt or _r.txt */
} TutorialBustUp;
_Static_assert(sizeof(TutorialBustUp) == 0xb4, "TutorialBustUp");

/* dims the screen except a rectangle or circle, using DuelTransition (vtable Spotlight_Vtable) */
typedef struct Spotlight {
    ScreenObject object;        /* 0x00 */
    uint8_t shown;              /* 0x10  wanted, one update late */
    uint8_t wanted;             /* 0x11 */
} Spotlight;
_Static_assert(sizeof(Spotlight) == 0x14, "Spotlight");

/* over the duel while a lesson runs (vtable Tutorial_Vtable) */
typedef struct Tutorial {
    ScreenObject object;        /* 0x00 */
    uint32_t unknown_10;        /* 0x10 */
    int32_t lock;               /* 0x14  0 when the player may act */
    uint32_t unknown_18;        /* 0x18 */
    uint32_t allowed_places;    /* 0x1c  bit mask */
    Layout back;                /* 0x20  tutorial/back.txt */
    TutorialBustUp bust_up;     /* 0xac */
    Balloon balloon;            /* 0x160 */
    Spotlight spotlight;        /* 0x224 */
} Tutorial;
_Static_assert(offsetof(Tutorial, bust_up) == 0xac, "Tutorial.bust_up");
_Static_assert(offsetof(Tutorial, balloon) == 0x160, "Tutorial.balloon");
_Static_assert(offsetof(Tutorial, spotlight) == 0x224, "Tutorial.spotlight");

typedef struct TutorialMenu {   /* vtable TutorialMenu_Vtable */
    Screen screen;              /* 0x00 */
    int32_t selected;           /* 0x10  -1 none */
    int32_t time;               /* 0x14 */
    int32_t item_count;         /* 0x18 */
    Layout pictures;            /* 0x1c  tutorial/menu.txt */
    Balloon balloon;            /* 0xa8 */
    TutorialBustUp bust_up;     /* 0x16c */
    Vector unknown_220;         /* 0x220 */
} TutorialMenu;
_Static_assert(sizeof(TutorialMenu) == 0x230, "TutorialMenu");
_Static_assert(offsetof(TutorialMenu, bust_up) == 0x16c, "TutorialMenu.bust_up");

/* a balloon for each player in a network duel (vtable Chat_Vtable) */
typedef struct Chat {
    ScreenObject object;        /* 0x00 */
    Balloon balloons[2];        /* 0x10 */
    String lines[2];            /* 0x198 */
    uint32_t time_left[2];      /* 0x1b8 */
} Chat;
_Static_assert(sizeof(Chat) == 0x1c0, "Chat");
_Static_assert(offsetof(Chat, lines) == 0x198, "Chat.lines");
