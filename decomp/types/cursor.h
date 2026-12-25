/* Input, the cursor on the table, dialogs and picking cards */
#pragma once
#include "duel.h"

/* bits of Input_Pressed and Input_Held */
enum input {
    INPUT_CONFIRM_KEY = 1,
    INPUT_CANCEL_KEY = 2,
    INPUT_SPACE = 8,
    INPUT_RIGHT = 0x10,
    INPUT_LEFT = 0x20,
    INPUT_UP = 0x40,
    INPUT_DOWN = 0x80,
    INPUT_RIGHT_CLICK = 0x100,
    INPUT_CLICK = 0x200,
    INPUT_NEXT_ACTION = 0x400,      /* the next action of the menu */
    INPUT_CONFIRM = INPUT_CLICK | INPUT_CONFIRM_KEY,
    INPUT_CANCEL = INPUT_RIGHT_CLICK | INPUT_CANCEL_KEY,
};

/* Dialog_SetKind(kind, param). The answer is Dialog_Answer */
enum dialog_kind {
    DIALOG_MESSAGE = 0,
    DIALOG_YES_NO = 1,              /* param: which one is marked at first */
    DIALOG_TWO_CHOICES = 2,         /* the text's last lines are the choices */
    DIALOG_THREE_CHOICES = 3,
    DIALOG_MONSTER_TYPE = 4,
    DIALOG_ATTRIBUTES = 5,          /* param: how many, from bit 8 which are allowed */
    DIALOG_POSITION = 6,            /* param: the monster's kind */
    DIALOG_COIN = 7,
    DIALOG_DISCARD = 8,
    DIALOG_RITUAL_LEVELS = 9,
};

/* the card the pointer is on */
typedef struct CursorSpot {
    uint32_t player;
    int32_t place;                  /* enum place, only 0 and 5 for the rows, index is the place in the row */
    int32_t index;
} CursorSpot;
typedef struct Cursor {
    uint32_t moved;                 /* 0x00  bit 0: the keys moved it */
    CursorSpot now;                 /* 0x04  Cursor_Player, Cursor_Place, Cursor_Index */
    CursorSpot wanted;              /* 0x10  set by Cursor_Set */
    CursorSpot old;                 /* 0x1c  Cursor_OldPlayer, Cursor_OldPlace, Cursor_OldIndex */
    uint32_t unknown[3];            /* 0x28  not the cursor's, belongs to a card on its way */
} Cursor;
_Static_assert(sizeof(Cursor) == 0x34 && offsetof(Cursor, old) == 0x1c, "Cursor");

/* what the player may click on, for Pick_ClickedOn: these for himself, << 16 for the other player */
enum pick {
    PICK_HAND = 1,
    PICK_SET_SPELL = 2,
    PICK_SPELL = 4,
    PICK_TRAP = 8,
    PICK_SET_MONSTER = 0x10,
    PICK_MONSTER = 0x20,
    PICK_IN_ATTACK = 0x40,
    PICK_IN_DEFENSE = 0x80,
};

/* the list of cards to pick from, filled by Selection_Build */
typedef struct Selection {
    uint16_t player : 1;            /* 0x000 */
    uint16_t why : 15;              /*        what the cards are picked for */
    uint16_t picked;                /* 0x002  Selection_Picked */
    Card cards[128];                /* 0x004  Selection_Cards */
    struct {
        uint8_t reason;             /* what it was offered for: where it comes from, or what it would be */
        uint8_t number;             /* when it was picked, 0 not at all */
    } marks[128];                   /* 0x204  Selection_Marks */
    uint16_t count;                 /* 0x304  Selection_Count */
    uint16_t unknown306;
} Selection;
_Static_assert(sizeof(Selection) == 0x308 && offsetof(Selection, marks) == 0x204, "Selection");
#define CURSOR (*(Cursor *)(ADDR(Cursor_Player) - 4))
#define SELECTION (*(Selection *)(ADDR(Selection_Picked) - 2))
