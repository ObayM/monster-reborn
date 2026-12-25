/* The rock paper scissors screen that decides who goes first */
#pragma once
#include "std.h"
#include "image_list.h"

typedef struct Janken {
    uint32_t vtbl;              /* 0x00 */
    uint32_t next_screen;       /* 0x04  told what to do when this one is done */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t game;              /* 0x0c */
    Layout pictures;            /* 0x10  janken/janken.txt */
    int32_t unknown_9c;         /* 0x9c */
    int32_t state;              /* 0xa0  0 to 7 */
    int32_t net_stage;          /* 0xa4  set by the messages */
    int32_t timer;              /* 0xa8 */
    int32_t their_scroll;       /* 0xac  reel positions in pixels << 8 */
    int32_t their_target;       /* 0xb0 */
    int32_t my_scroll;          /* 0xb4 */
    int32_t my_target;          /* 0xb8 */
    int32_t speed;              /* 0xbc */
    int32_t slide_step;         /* 0xc0 */
    int32_t pick;               /* 0xc4  hand on the reel, % 3 is which */
    int32_t other_pick;         /* 0xc8 */
    int32_t other_requested;    /* 0xcc  0 to 2 once the opponent has chosen, else -1 */
    int32_t result;             /* 0xd0  0 draw, 1 won, 2 lost */
    int32_t rounds;             /* 0xd4 */
    int32_t turn_choice;        /* 0xd8  -1 until chosen */
    uint8_t net_done;           /* 0xdc */
    int32_t card_width;         /* 0xe0 */
    int32_t card_height;        /* 0xe4 */
    int32_t unknown_e8;         /* 0xe8 */
    int32_t left;               /* 0xec  200 */
    int32_t right;              /* 0xf0  600 */
    int32_t upper_top;          /* 0xf4 */
    int32_t upper_bottom;       /* 0xf8 */
    int32_t lower_top;          /* 0xfc */
    int32_t lower_bottom;       /* 0x100 */
} Janken;
_Static_assert(sizeof(Janken) == 0x104, "Janken");
_Static_assert(offsetof(Janken, state) == 0xa0, "Janken.state");
_Static_assert(offsetof(Janken, lower_bottom) == 0x100, "Janken.lower_bottom");

/* the messages Janken_Send takes, also the first word of the network packet */
enum {
    JANKEN_MSG_READY = 0xfc64,
    JANKEN_MSG_HAND = 0xfc65,
    JANKEN_MSG_TURN = 0xfc66,
    JANKEN_MSG_DONE = 0xfc67,
};
