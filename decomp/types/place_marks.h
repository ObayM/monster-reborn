/* Marks over the cards picked as tributes and fusion materials, and the list that holds them (PlaceMarks_Instance) */
#pragma once
#include "image_list.h"
#include "screen_object.h"

enum {
    PLACEMARK_DELETE = 0x00,
    PLACEMARK_IS_BUSY = 0x04,
    PLACEMARK_UPDATE = 0x08,
    PLACEMARK_DRAW = 0x0c,
    PLACEMARK_GET_SPOT = 0x10,  /* the CardSpot it is on */
    PLACEMARK_RELEASE = 0x14,   /* lets the animation run to its end */
};

typedef struct TributeMark {    /* vtable TributeMark_Vtable, duel/effect/sacrifice.txt */
    ScreenObject object;        /* 0x00 */
    uint8_t released;           /* 0x10  until then time stops at 0x80 */
    int32_t time;               /* 0x14  to 0x180 */
    int32_t angle;              /* 0x18 */
    int32_t x;                  /* 0x1c */
    int32_t y;                  /* 0x20 */
    uint16_t spot;              /* 0x24 */
    Layout pictures;            /* 0x28 */
    int32_t ring[8][2];         /* 0xb4  random points around the card */
} TributeMark;
_Static_assert(sizeof(TributeMark) == 0xf4, "TributeMark");
_Static_assert(offsetof(TributeMark, ring) == 0xb4, "TributeMark.ring");

typedef struct FusionMark {     /* vtable FusionMark_Vtable, duel/effect/fusion.txt */
    ScreenObject object;        /* 0x00 */
    uint8_t released;           /* 0x10 */
    int32_t time;               /* 0x14 */
    int32_t angle;              /* 0x18 */
    uint16_t spot;              /* 0x1c */
    uint32_t place;             /* 0x20  what lies there, 0 for none */
    Layout pictures;            /* 0x24 */
} FusionMark;
_Static_assert(sizeof(FusionMark) == 0xb0, "FusionMark");
_Static_assert(offsetof(FusionMark, pictures) == 0x24, "FusionMark.pictures");

typedef struct PlaceMarks {
    uint32_t vtbl;              /* 0x00 */
    Vector marks;               /* 0x04  of SharedRef to TributeMark or FusionMark */
} PlaceMarks;
_Static_assert(offsetof(PlaceMarks, marks) == 0x04, "PlaceMarks.marks");
