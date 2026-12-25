/* The save file (vtable SaveFile_Vtable) and the object that holds it together with the saved decks */
#pragma once
#include "std.h"

typedef struct SaveFile {
    uint8_t file[0x30];         /* 0x00  the game's file class, vtable first */
    uint8_t needs_reset;        /* 0x30 */
    uint8_t unknown_31[3];      /* 0x31 */
    String path;                /* 0x34 */
} SaveFile;
_Static_assert(sizeof(SaveFile) == 0x44, "SaveFile");

/* a block of bytes that grows (vtable Buffer_Vtable) */
typedef struct Buffer {
    uint32_t vtbl;              /* 0x00 */
    uint8_t flag;               /* 0x04 */
    uint8_t *data;              /* 0x08 */
    uint32_t length;            /* 0x0c */
    uint32_t room;              /* 0x10 */
} Buffer;
_Static_assert(sizeof(Buffer) == 0x14, "Buffer");

typedef struct DeckStore {
    uint32_t unknown_00;        /* 0x00 */
    Vector entries;             /* 0x04  16 bytes each */
    Buffer buffer;              /* 0x14 */
    uint8_t unknown_28[0xc];    /* 0x28 */
    SaveFile save;              /* 0x34 */
    String name;                /* 0x78 */
    uint32_t unknown_88;        /* 0x88 */
    uint8_t unknown_8c;         /* 0x8c */
} DeckStore;
_Static_assert(sizeof(DeckStore) == 0x90, "DeckStore");
_Static_assert(offsetof(DeckStore, save) == 0x34, "DeckStore.save");
