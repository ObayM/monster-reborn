/* The duel screen (vtable DuelField_Vtable, DuelField_Instance): the field, the cards on it and everything drawn over them */
#pragma once
#include "affect_marks.h"
#include "card_view.h"
#include "field_view.h"
#include "image_list.h"
#include "screen.h"

typedef struct DuelField {
    uint32_t vtbl;              /* 0x00 */
    uint32_t scenes;            /* 0x04  what the next screen is asked from */
    uint8_t unknown_08[4];      /* 0x08 */
    uint32_t game;              /* 0x0c  the app object */
    uint8_t transition[0x2c];   /* 0x10  vtable DuelTransition_Vtable, fades the screen in and out */
    uint8_t card_panel[0x2d4];  /* 0x3c  details of the card pointed at */
    FieldView field;            /* 0x310 */
    CardViews cards;            /* 0x47c */
    AffectMarks affect;         /* 0xd3c */
    uint8_t life[2][0x40];      /* 0xe68  life point displays */
    Layout life_pictures;       /* 0xee8  duel/life/lifepoint.txt */
    Layout match_pictures;      /* 0xf74  duel/life/match.txt */
    uint32_t pointer[2];        /* 0x1000 vtable DuelPointer_Vtable, Duel_Pointer */
    uint8_t phase_bar[0x158];   /* 0x1008 */
    uint8_t attack[0xd0];       /* 0x1160 */
    uint8_t help[0xa8];         /* 0x1230 */
    uint8_t place_marks[0x14];  /* 0x12d8 */
    uint8_t chain_marks[0x14];  /* 0x12ec */
    uint32_t duel;              /* 0x1300 the rules side, stepped every frame */
    SharedRef popup;            /* 0x1304 */
    uint32_t draw_mask;         /* 0x1314 */
    int32_t cursor_x;           /* 0x1318 */
    int32_t cursor_y;           /* 0x131c */
    int32_t hover_frames;       /* 0x1320 frames the cursor has not moved */
    uint32_t overlays_vtbl;     /* 0x1324 an object list */
    Vector overlays;            /* 0x1328 of SharedRef */
    SharedRef tutorial;         /* 0x1338 */
} DuelField;
_Static_assert(sizeof(DuelField) == 0x1348, "DuelField");
_Static_assert(offsetof(DuelField, cards) == 0x47c, "DuelField.cards");
_Static_assert(offsetof(DuelField, popup) == 0x1304, "DuelField.popup");
