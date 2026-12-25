/* A set of pictures loaded by file name (vtable ImageList_Vtable), and the kind described by a layout file (Layout_Vtable) */
#pragma once
#include "std.h"

/* a pointer that may own its object, like std::auto_ptr */
typedef struct OwnedPtr {
    uint8_t owns;               /* 0x00 */
    void *ptr;                  /* 0x04 */
} OwnedPtr;
_Static_assert(sizeof(OwnedPtr) == 8, "OwnedPtr");

typedef struct ImageList {
    uint32_t vtbl;              /* 0x00 */
    uint32_t count;             /* 0x04 */
    uint32_t names;             /* 0x08  8 bytes each, the first 4 the file name */
    uint8_t unknown_0c[0x3c];   /* 0x0c  the base class's arrays, one entry per picture */
    uint8_t flag;               /* 0x48 */
    SharedRef ref;              /* 0x4c */
    Vector images;              /* 0x5c  of OwnedPtr to Surface */
    uint8_t has_load_options;   /* 0x6c */
    uint32_t load_option_a;     /* 0x70 */
    uint32_t load_option_b;     /* 0x74 */
    uint32_t load_option_c;     /* 0x78 */
} ImageList;
_Static_assert(sizeof(ImageList) == 0x7c, "ImageList");
_Static_assert(offsetof(ImageList, ref) == 0x4c, "ImageList.ref");
_Static_assert(offsetof(ImageList, images) == 0x5c, "ImageList.images");

typedef struct Layout {
    ImageList list;             /* 0x00 */
    String name;                /* 0x7c  a '?' in it is filled in before loading */
} Layout;
_Static_assert(sizeof(Layout) == 0x8c, "Layout");

enum {
    IMAGELIST_SET_REF = 0x28,
    IMAGELIST_GET_REF = 0x2c,
    IMAGELIST_DELETE = 0x34,
    IMAGELIST_RESET = 0x38,
    IMAGELIST_FREE = 0x3c,
    IMAGELIST_LOAD = 0x40,
    IMAGELIST_RESIZE = 0x44,
    IMAGELIST_FREE_ALL = 0x48,
};
