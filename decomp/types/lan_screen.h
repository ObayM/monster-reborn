/* The screen that names the two players and connects them over the network */
#pragma once
#include "image_list.h"

/* a game found on the network, as a line of the list */
typedef struct LanGame {
    uint32_t unknown_00;        /* 0x00 */
    String name;                /* 0x04 */
    uint8_t text_sprite[0xdc];  /* 0x14  a TextSprite */
} LanGame;
_Static_assert(sizeof(LanGame) == 0xf0, "LanGame");

typedef struct LanScreen {
    uint32_t vtbl;              /* 0x00 */
    uint32_t scenes;            /* 0x04  told the next screen */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t game;              /* 0x0c  Game */
    Layout pictures;            /* 0x10  lan_duel/connect.txt */
    uint32_t state;             /* 0x9c */
    int32_t substate;           /* 0xa0 */
    int32_t time;               /* 0xa4 */
    String player_name;         /* 0xa8 */
    uint32_t port;              /* 0xb8  0xa0d unless the registry says otherwise */
    String host_name;           /* 0xbc */
    int32_t slide_y;            /* 0xcc */
    int32_t pointed_game;       /* 0xd0 */
    int32_t side;               /* 0xd4  which of the two ways of connecting, -1 none */
    int32_t next_scene;         /* 0xd8 */
    uint8_t name_input[0xb1c];  /* 0xdc  a text box */
    Vector games;               /* 0xbf8  of SharedRef to LanGame */
} LanScreen;
_Static_assert(sizeof(LanScreen) == 0xc08, "LanScreen");
_Static_assert(offsetof(LanScreen, state) == 0x9c, "LanScreen.state");
_Static_assert(offsetof(LanScreen, games) == 0xbf8, "LanScreen.games");
