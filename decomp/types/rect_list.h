/* The list of screen rectangles that need painting again */
#pragma once
#include "std.h"

/* a counted array that SharedRef-like rings can hand around (vtables RectArray_Vtable rects, ScoreArray_Vtable scores) */
typedef struct SharedArray SharedArray;
struct SharedArray {
    uint32_t vtbl;          /* 0x00 */
    void *data;             /* 0x04 */
    uint32_t stride;        /* 0x08 */
    uint32_t count;         /* 0x0c */
    SharedArray *next;      /* 0x10 */
    SharedArray *prev;      /* 0x14 */
};
_Static_assert(sizeof(SharedArray) == 0x18, "SharedArray");

typedef struct RectList {
    uint32_t vtbl;          /* 0x00  RectList_Vtable */
    SharedArray work;       /* 0x04  16-byte rectangles */
    SharedArray scores;     /* 0x1c  4 bytes each */
    uint32_t count;         /* 0x34 */
    uint32_t merge_count;   /* 0x38  what RectList_Reserve was given */
    Vector rects;           /* 0x3c  of SharedRef to RECT */
} RectList;
_Static_assert(sizeof(RectList) == 0x4c, "RectList");
_Static_assert(offsetof(RectList, rects) == 0x3c, "RectList.rects");
