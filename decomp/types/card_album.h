/* The card list screen: the trunk fifty cards to a page, and the card details beside them */
#pragma once
#include "std.h"
#include "card_info.h"
#include "image_list.h"
#include "number_font.h"

/* the scroll bar of the card details here (vtable AlbumScrollBar_Vtable), a ScrollBar without the style */
typedef struct AlbumScrollBar {
    uint8_t scroll_bar[0x64];   /* 0x00  the fields of ScrollBar in duel_list.h */
    Layout pictures;            /* 0x64 */
} AlbumScrollBar;
_Static_assert(sizeof(AlbumScrollBar) == 0xf0, "AlbumScrollBar");

typedef struct AlbumCardInfo {  /* vtable AlbumCardInfo_Vtable */
    CardInfo info;              /* 0x000 */
    Layout pictures;            /* 0x1e0  list/list_detail.txt */
    AlbumScrollBar scroll;      /* 0x26c */
} AlbumCardInfo;
_Static_assert(sizeof(AlbumCardInfo) == 0x35c, "AlbumCardInfo");
_Static_assert(offsetof(AlbumCardInfo, scroll) == 0x26c, "AlbumCardInfo.scroll");

/* what CardAlbum.pointed can be besides a card, 0 to 49 */
enum {
    ALBUM_PREVIOUS = 0x32,
    ALBUM_NEXT = 0x33,
    ALBUM_BACK = -1,
    ALBUM_ALL = -2,             /* these two switch the filter */
    ALBUM_NEWEST = -3,
};

typedef struct CardAlbum {
    uint32_t vtbl;              /* 0x000 */
    uint8_t unknown_04[8];      /* 0x004 */
    uint32_t game;              /* 0x00c  Game */
    uint8_t unknown_10[4];      /* 0x010 */
    AlbumCardInfo card_info;    /* 0x014 */
    NumberFont digits;          /* 0x370 */
    Layout pictures;            /* 0x37c  list/list_scene.txt, its names also hold positions */
    int32_t still_frames;       /* 0x408 */
    int32_t sparkle_time;       /* 0x40c */
    int32_t opening;            /* 0x410  0x100 open */
    int32_t last_mouse_x;       /* 0x414 */
    int32_t last_mouse_y;       /* 0x418 */
    int32_t grid_x;             /* 0x41c */
    int32_t grid_y;             /* 0x420 */
    int32_t page;               /* 0x424 */
    int32_t previous_page;      /* 0x428 */
    int32_t pointed;            /* 0x42c  ALBUM_ or the card's place on the page */
    int32_t owned_count;        /* 0x430 */
    int32_t count;              /* 0x434 */
    int32_t page_count;         /* 0x438 */
    uint8_t filter;             /* 0x43c */
    uint8_t has_older;          /* 0x43d */
    int32_t slide;              /* 0x440  of a page change, -0x100 or 0x100 to 0 */
    uint32_t cards_vtbl;        /* 0x444  an AutoArray of card numbers */
    int32_t *cards;             /* 0x448 */
    uint8_t cards_owned;        /* 0x44c */
} CardAlbum;
_Static_assert(offsetof(CardAlbum, card_info) == 0x14, "CardAlbum.card_info");
_Static_assert(offsetof(CardAlbum, pictures) == 0x37c, "CardAlbum.pictures");
_Static_assert(offsetof(CardAlbum, page) == 0x424, "CardAlbum.page");
_Static_assert(sizeof(CardAlbum) == 0x450, "CardAlbum");
