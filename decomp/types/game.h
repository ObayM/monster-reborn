/* The one object that is the whole program: window, input, screen and saves (vtable Game_Vtable) */
#pragma once
#include "display.h"
#include "game_mouse.h"
#include "stage.h"
#include "deck_store.h"

typedef struct Game {
    uint32_t vtbl;              /* 0x00 */
    uint32_t unknown_04;        /* 0x04 */
    uint32_t vtbl2;             /* 0x08  second base, 0x5da570 */
    Display display;            /* 0x0c */
    uint32_t main_window[2];    /* 0x240 window message handler: vtable and the Game */
    GameMouse mouse;            /* 0x248 */
    uint8_t pointer[0x110];     /* 0x27c the pointer drawn on screen */
    Stage stage;                /* 0x38c */
    uint8_t keys[0x9fc];        /* 0x410 */
    uint8_t keyboard[0x128];    /* 0xe0c */
    uint32_t unknown_f34;       /* 0xf34 */
    uint8_t registry[0x20];     /* 0xf38 */
    uint32_t codec;             /* 0xf58 only a vtable */
    uint32_t run_stamp[3];      /* 0xf5c */
    DeckStore deck_store;       /* 0xf68 */
    uint8_t session_manager[0x70]; /* 0xff8 */
    uint8_t unknown_1068;       /* 0x1068 */
} Game;
_Static_assert(offsetof(Game, mouse) == 0x248, "Game.mouse");
_Static_assert(offsetof(Game, stage) == 0x38c, "Game.stage");
_Static_assert(offsetof(Game, deck_store) == 0xf68, "Game.deck_store");
_Static_assert(offsetof(Game, unknown_1068) == 0x1068, "Game.unknown_1068");
