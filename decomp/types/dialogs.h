/* The kinds of popup the duel asks its questions with (Dialog_Run makes them) */
#pragma once
#include "popup.h"

typedef struct OkDialog {       /* vtable OkDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    DialogButton ok;            /* 0xe8 */
} OkDialog;
_Static_assert(sizeof(OkDialog) == 0x120, "OkDialog");

typedef struct YesNoDialog {    /* vtable YesNoDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    DialogButton yes;           /* 0xe8 */
    DialogButton no;            /* 0x120 */
} YesNoDialog;
_Static_assert(sizeof(YesNoDialog) == 0x158, "YesNoDialog");

typedef struct ChoiceDialog {   /* vtable ChoiceDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    int32_t count;              /* 0xe8 */
    int32_t selected;           /* 0xec */
    int32_t auto_answer;        /* 0xf0  negative when it has to be asked */
    Vector buttons;             /* 0xf4  of SharedRef to DialogButton */
} ChoiceDialog;
_Static_assert(sizeof(ChoiceDialog) == 0x104, "ChoiceDialog");

/* attack or defense: the card shown both ways (vtable PositionDialog_Vtable) */
typedef struct PositionDialog {
    Dialog dialog;              /* 0x00 */
    uint8_t cards[2][0xb8];     /* 0xe8  cards as drawn on the table */
    uint32_t unknown_258;       /* 0x258 */
} PositionDialog;
_Static_assert(sizeof(PositionDialog) == 0x25c, "PositionDialog");

typedef struct CoinDialog {     /* vtable CoinDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    Layout coins;               /* 0xe8 */
    int32_t highlighted;        /* 0x174  -1 none */
    int32_t chosen_time;        /* 0x178 */
} CoinDialog;
_Static_assert(sizeof(CoinDialog) == 0x17c, "CoinDialog");

typedef struct DiscardDialog {  /* vtable DiscardDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    uint32_t card_pictures;     /* 0xe8  holds the shared card pictures (vtable CardArt_Vtable) */
} DiscardDialog;
_Static_assert(sizeof(DiscardDialog) == 0xec, "DiscardDialog");

typedef struct RitualDialog {   /* vtable RitualDialog_Vtable */
    Dialog dialog;              /* 0x00 */
    Layout icons;               /* 0xe8 */
    int32_t level_count;        /* 0x174 */
} RitualDialog;
_Static_assert(sizeof(RitualDialog) == 0x178, "RitualDialog");

/* declaring one of the 20 monster types, ten to a row (vtable TypeDialog_Vtable) */
typedef struct TypeDialog {
    Dialog dialog;              /* 0x00 */
    Layout icons;               /* 0xe8 */
    uint8_t name_style[0x14];   /* 0x174 */
    int32_t selected;           /* 0x188 */
    int32_t shown;              /* 0x18c  the one whose name is written */
    int32_t chosen_time;        /* 0x190 */
} TypeDialog;
_Static_assert(sizeof(TypeDialog) == 0x194, "TypeDialog");

/* declaring attributes, the answer is a bit mask (vtable AttributeDialog_Vtable) */
typedef struct AttributeDialog {
    Dialog dialog;              /* 0x00 */
    Layout icons;               /* 0xe8 */
    uint8_t name_style[0x14];   /* 0x174 */
    int32_t current;            /* 0x188 */
    int32_t shown;              /* 0x18c */
    int32_t chosen_time;        /* 0x190 */
    int32_t picked;             /* 0x194 */
    int32_t wanted;             /* 0x198 */
    uint32_t allowed;           /* 0x19c  bit mask */
} AttributeDialog;
_Static_assert(sizeof(AttributeDialog) == 0x1a0, "AttributeDialog");
_Static_assert(offsetof(AttributeDialog, allowed) == 0x19c, "AttributeDialog.allowed");
