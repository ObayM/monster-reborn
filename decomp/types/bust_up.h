/* The character cut-ins (bust ups), the trial panel and the screen that runs one of them between scenes */
#pragma once
#include "image_list.h"

/* slots of every class here but the screen */
enum {
    BUSTUP_DELETE = 0x00,
    BUSTUP_IS_ACTIVE = 0x04,
    BUSTUP_UPDATE = 0x08,
    BUSTUP_DRAW = 0x0c,
};

typedef struct BustUpSummon {   /* vtable BustUpSummon_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c */
    uint32_t mode;              /* 0x10  0: summon.txt, else summon2.txt */
    int32_t time;               /* 0x14 */
    Layout pictures;            /* 0x18 */
} BustUpSummon;
_Static_assert(sizeof(BustUpSummon) == 0xa4, "BustUpSummon");

typedef struct BustUpStart {    /* vtable BustUpStart_Vtable, base BustUpStart_BaseVtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c */
    uint32_t variant;           /* 0x10  random, 0 to 2 */
    int32_t time;               /* 0x14 */
    Layout pictures;            /* 0x18  bust_up/start.txt */
} BustUpStart;
_Static_assert(sizeof(BustUpStart) == 0xa4, "BustUpStart");

typedef struct BustUpResult {   /* vtable BustUpResult_Vtable, base BustUpResult_BaseVtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c */
    int32_t time;               /* 0x10 */
    uint32_t sound;             /* 0x14  0x10000059 lose, 0x1000005c draw, 0x1000005d win */
    int32_t random_offset;      /* 0x18 */
    Layout pictures;            /* 0x1c  bust_up/win.txt, lose.txt or draw.txt */
} BustUpResult;
_Static_assert(sizeof(BustUpResult) == 0xa8, "BustUpResult");

typedef struct BustUpReaction { /* vtable BustUpReaction_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c  0xf01 */
    int32_t time;               /* 0x10 */
    uint32_t sound;             /* 0x14 */
    uint32_t next_sound;        /* 0x18 */
    uint8_t blocking;           /* 0x1c  the duel waits for it */
    Layout pictures;            /* 0x20 */
    SharedRef picture;          /* 0xac  Surface */
} BustUpReaction;
_Static_assert(sizeof(BustUpReaction) == 0xbc, "BustUpReaction");
_Static_assert(offsetof(BustUpReaction, pictures) == 0x20, "BustUpReaction.pictures");

typedef struct TrialPanel {     /* vtable TrialPanel_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c */
    int32_t time;               /* 0x10 */
    Layout pictures;            /* 0x14  title/trial.txt */
} TrialPanel;
_Static_assert(sizeof(TrialPanel) == 0xa0, "TrialPanel");

/* BustUpScreen_Kind */
enum { BUSTUPSCREEN_START, BUSTUPSCREEN_RESULT, BUSTUPSCREEN_TRIAL };
