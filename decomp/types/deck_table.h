/* The deck editor's cards: main, side, fusion and trunk rows, what is selected, and undo (vtable DeckTable_Vtable) */
#pragma once
#include "std.h"
#include "image_list.h"
#include "label.h"

enum {
    DECK_ROW_MAIN = 0,
    DECK_ROW_SIDE = 1,
    DECK_ROW_FUSION = 2,
    DECK_ROW_TRUNK = 3,
};

/* an element of DeckTable.all and DeckTable.shown points at one */
typedef struct CardEntry {
    uint32_t card;              /* 0x00 */
    int32_t count;              /* 0x04 */
    int32_t first;              /* 0x08  copies in the entries before it */
} CardEntry;
_Static_assert(sizeof(CardEntry) == 0x0c, "CardEntry");

/* one move of cards that can be taken back */
typedef struct UndoStep {
    Vector cards;               /* 0x00  8 bytes each, an OwnedPtr to the card number */
    int32_t from_row;           /* 0x10 */
    int32_t to_row;             /* 0x14 */
} UndoStep;
_Static_assert(sizeof(UndoStep) == 0x18, "UndoStep");

typedef struct UndoRing {
    UndoStep steps[9];          /* 0x00 */
    int32_t current;            /* 0xd8 */
    int32_t newest;             /* 0xdc */
    int32_t oldest;             /* 0xe0 */
} UndoRing;
_Static_assert(sizeof(UndoRing) == 0xe4, "UndoRing");

typedef struct TypeAhead {
    uint32_t unknown_00;        /* 0x00 */
    String typed;               /* 0x04 */
    uint32_t unknown_14;        /* 0x14 */
    Vector *cards;              /* 0x18  the row it searches */
} TypeAhead;
_Static_assert(sizeof(TypeAhead) == 0x1c, "TypeAhead");

/* dragging a rectangle around cards */
typedef struct SelectBox {
    int32_t state;              /* 0x00 */
    uint8_t outline[0x14c];     /* 0x04  the dashed rectangle, a screen object */
    int32_t press_x;            /* 0x150 */
    int32_t press_y;            /* 0x154 */
    int32_t unknown_158;        /* 0x158 */
    uint8_t unknown_15c[0x0c];  /* 0x15c */
} SelectBox;
_Static_assert(sizeof(SelectBox) == 0x168, "SelectBox");

typedef struct DeckTable {
    uint32_t vtbl;              /* 0x00 */
    int32_t cursor_area;        /* 0x04  0 to 4, what the keyboard is on */
    int32_t cursor[5];          /* 0x08  the position in each area */
    int32_t cursor_row;         /* 0x1c */
    Vector rows[4];             /* 0x20  of SharedRef to CardTile, by DECK_ROW_ */
    SharedRef trunk_card;       /* 0x60  the tile being dragged out of the trunk */
    Vector all[4];              /* 0x70  of SharedRef to CardEntry */
    Vector shown[4];            /* 0xb0  the same after sorting and filtering */
    int32_t unknown_f0[4];      /* 0xf0 */
    int32_t sort[4];            /* 0x100 */
    uint32_t cursor_time;       /* 0x110 */
    Layout pictures;            /* 0x114 */
    int32_t selected;           /* 0x1a0  index in its row, -1 for none */
    uint32_t selected_card;     /* 0x1a4 */
    int32_t selected_row;       /* 0x1a8 */
    int32_t anim_state;         /* 0x1ac  0 when the table is not animating */
    int32_t anim_time;          /* 0x1b0 */
    int32_t columns;            /* 0x1b4 */
    int32_t key_repeat;         /* 0x1b8 */
    int32_t unknown_1bc;        /* 0x1bc */
    uint8_t unknown_1c0[0x40];  /* 0x1c0 */
    int32_t source;             /* 0x200  index of the card picked up */
    int32_t source_row;         /* 0x204 */
    uint8_t holding;            /* 0x208 */
    Label counts[8];            /* 0x20c */
    int32_t totals[8];          /* 0x8cc  cards by type, side and fusion */
    int32_t mode;               /* 0x8ec  0 editing the deck, 1 changing the side deck in a match */
    int32_t drag_row;           /* 0x8f0 */
    TypeAhead type_ahead[4];    /* 0x8f4 */
    UndoRing undo;              /* 0x964 */
    SharedRef dialog;           /* 0xa48 */
    SharedRef side_counter;     /* 0xa58  only in mode 1, its object has the balance at 0x9c */
    Vector badges;              /* 0xa68  of SharedRef to the "new" badges, 10 of them */
    SelectBox select_box;       /* 0xa78 */
    Vector flying;              /* 0xbe0  tiles on their way back to the trunk */
    uint8_t show_details;       /* 0xbf0 */
    uint32_t held;              /* 0xbf4  CardTile being held */
} DeckTable;
_Static_assert(sizeof(DeckTable) == 0xbf8, "DeckTable");
_Static_assert(offsetof(DeckTable, counts) == 0x20c, "DeckTable.counts");
_Static_assert(offsetof(DeckTable, undo) == 0x964, "DeckTable.undo");
_Static_assert(offsetof(DeckTable, held) == 0xbf4, "DeckTable.held");
