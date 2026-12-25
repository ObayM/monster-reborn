/* Assets listed by file name, loaded when asked for and dropped by priority or age.
 * The base of ImageList (image_list.h) and SoundList */
#pragma once
#include "std.h"

/* an array that may own its memory */
typedef struct OwnedArray {
    uint32_t vtbl;              /* 0x00 */
    void *data;                 /* 0x04 */
    uint8_t owns;               /* 0x08 */
} OwnedArray;
_Static_assert(sizeof(OwnedArray) == 0x0c, "OwnedArray");

typedef struct AssetEntry {
    char *name;                 /* 0x00 */
    int32_t priority;           /* 0x04 */
} AssetEntry;
_Static_assert(sizeof(AssetEntry) == 8, "AssetEntry");

/* vtable AssetList_Vtable */
typedef struct AssetList {
    uint32_t vtbl;              /* 0x00 */
    int32_t count;              /* 0x04 */
    AssetEntry *entries;        /* 0x08 */
    OwnedArray loaded;          /* 0x0c  a byte per slot */
    OwnedArray priority;        /* 0x18  an int per slot */
    OwnedArray age;             /* 0x24  an int per slot */
    OwnedArray file_entries;    /* 0x30  AssetEntry read from a list file */
    OwnedArray file_names;      /* 0x3c  their String names */
    uint8_t can_refill;         /* 0x48 */
    SharedRef tag;              /* 0x4c */
} AssetList;
_Static_assert(sizeof(AssetList) == 0x5c, "AssetList");
_Static_assert(offsetof(AssetList, file_entries) == 0x30, "AssetList.file_entries");
_Static_assert(offsetof(AssetList, tag) == 0x4c, "AssetList.tag");

enum {
    ASSETLIST_LOAD_FROM_FILE = 0x00,
    ASSETLIST_SET_ENTRIES = 0x04,
    ASSETLIST_USE = 0x08,
    ASSETLIST_UNLOAD = 0x0c,
    ASSETLIST_UNLOAD_BY_PRIORITY = 0x10,
    ASSETLIST_UNLOAD_OLD = 0x18,
    ASSETLIST_AGE = 0x20,
    ASSETLIST_DELETE = 0x34,
    ASSETLIST_SET_COUNT = 0x38,
    ASSETLIST_FREE_SLOT = 0x3c,
    ASSETLIST_LOAD_SLOT = 0x40,
    ASSETLIST_RESIZE = 0x44,
    ASSETLIST_FREE_ALL = 0x48,
};
