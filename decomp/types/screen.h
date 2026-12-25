/* What every whole screen starts with, their numbers, and the small ones: intro, movie, title menu, tutorial menu */
#pragma once
#include "image_list.h"
#include "movie.h"

/* made by SceneFactory_CreateScene and kept by the SceneStack (base vtables Screen_BaseVtable, Screen_Vtable) */
typedef struct Screen {
    uint32_t vtbl;              /* 0x00 */
    uint32_t scenes;            /* 0x04  SceneStack, told the next screen */
    uint8_t unknown_08;         /* 0x08 */
    uint32_t game;              /* 0x0c  Game */
} Screen;
_Static_assert(sizeof(Screen) == 0x10, "Screen");

enum {
    SCREEN_UPDATE = 0x00,       /* also draws, takes the surface */
    SCREEN_ENTER = 0x0c,
    SCREEN_LEAVE = 0x10,
    SCREEN_DELETE = 0x1c,
};

/* the number the factory makes each one from */
enum screen_id {
    SCREEN_INTRO = 0,
    SCREEN_MOVIE = 1,
    SCREEN_TITLE = 2,
    SCREEN_DUEL = 3,
    SCREEN_RESULT = 4,          /* after a duel */
    SCREEN_TRUNK = 5,
    SCREEN_BUST_UP = 6,
    SCREEN_JANKEN = 7,
    SCREEN_DECK_EDIT = 8,
    SCREEN_TUTORIAL_MENU = 9,
    SCREEN_SIDE_DECK = 10,
    SCREEN_LAN = 11,
    SCREEN_ENDING = 12,
};

typedef struct IntroScreen {    /* vtable IntroScreen_Vtable */
    Screen screen;              /* 0x00 */
    int32_t step;               /* 0x10 */
    int32_t time;               /* 0x14 */
    Layout pictures;            /* 0x18  title/title.txt */
} IntroScreen;
_Static_assert(sizeof(IntroScreen) == 0xa4, "IntroScreen");

typedef struct MovieScreen {    /* vtable MovieScreen_Vtable */
    Screen screen;              /* 0x00 */
    MovieRef movie;             /* 0x10 */
} MovieScreen;
_Static_assert(offsetof(MovieScreen, movie) == 0x10, "MovieScreen.movie");

/* the scroll bar of the options menu, 15 steps of volume (vtable VolumeSlider_Vtable, scroll bar base ScrollBar_Vtable) */
typedef struct VolumeSlider {
    uint32_t vtbl;              /* 0x00 */
    SharedRef game;             /* 0x04  the mouse */
    int32_t origin_x;           /* 0x14 */
    int32_t x;                  /* 0x18 */
    int32_t origin_y;           /* 0x1c */
    int32_t y;                  /* 0x20 */
    int32_t pointed_part;       /* 0x24 */
    int32_t reported_part;      /* 0x28 */
    int32_t drag_mode;          /* 0x2c */
    int32_t drag_position;      /* 0x30 */
    int32_t unknown_34;         /* 0x34 */
    int32_t unknown_38;         /* 0x38 */
    uint8_t shown;              /* 0x3c */
    int32_t height;             /* 0x40 */
    int32_t arrow_width;        /* 0x44 */
    int32_t knob_width;         /* 0x48 */
    int32_t track_width;        /* 0x4c */
    uint8_t vertical;           /* 0x50  swaps x and y */
    int32_t value;              /* 0x54 */
    int32_t minimum;            /* 0x58 */
    int32_t maximum;            /* 0x5c */
    int32_t page_step;          /* 0x60 */
    uint32_t pictures;          /* 0x64  the title screen's options Layout */
} VolumeSlider;
_Static_assert(sizeof(VolumeSlider) == 0x68, "VolumeSlider");
_Static_assert(offsetof(VolumeSlider, value) == 0x54, "VolumeSlider.value");

typedef struct TitleScreen {    /* vtable TitleScreen_Vtable */
    Screen screen;              /* 0x00 */
    uint32_t state;             /* 0x10 */
    uint32_t next_state;        /* 0x14  entered after a transition */
    int32_t time;               /* 0x18 */
    int32_t unknown_1c;         /* 0x1c */
    int32_t choice;             /* 0x20  -1 none */
    Layout pictures;            /* 0x24  title/title.txt */
    Layout options;             /* 0xb0  title/option.txt */
    VolumeSlider volume;        /* 0x13c */
    SharedRef file_window;      /* 0x1a4 */
    SharedRef message_box;      /* 0x1b4 */
} TitleScreen;
_Static_assert(sizeof(TitleScreen) == 0x1c4, "TitleScreen");
_Static_assert(offsetof(TitleScreen, volume) == 0x13c, "TitleScreen.volume");
_Static_assert(offsetof(TitleScreen, file_window) == 0x1a4, "TitleScreen.file_window");
