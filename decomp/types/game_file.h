/* A file of the game, loose on disk or inside a .dat archive (vtable GameFile_Vtable, base GameFile_BaseVtable) */
#pragma once
#include "std.h"
#include "asset_list.h"

typedef struct GameFile {
    uint32_t vtbl;              /* 0x00 */
    uint32_t handle;            /* 0x04  FILE *, the archive's when it came from one */
    uint8_t *memory;            /* 0x08  the whole file, GlobalAlloc'd */
    uint32_t size;              /* 0x0c  of memory */
    uint8_t *data;              /* 0x10  memory, past the YPK1 mark if there is one */
    String path;                /* 0x14 */
    uint8_t encoded;            /* 0x24  YPK1 */
    uint8_t temporary;          /* 0x25  path is a temporary file to delete on close */
    uint8_t in_archive;         /* 0x26 */
    uint8_t in_memory;          /* 0x27  opened as "!address,size", memory isn't ours */
    uint32_t unpacked_size;     /* 0x28  differs from size when LZSS packed */
    uint32_t archive_offset;    /* 0x2c  where the file starts in the archive */
} GameFile;
_Static_assert(sizeof(GameFile) == 0x30, "GameFile");
_Static_assert(offsetof(GameFile, path) == 0x14, "GameFile.path");
_Static_assert(offsetof(GameFile, unpacked_size) == 0x28, "GameFile.unpacked_size");

enum {
    GAMEFILE_OPEN_IN_SEARCH_PATHS = 0x00,
    GAMEFILE_SAVE_DATA = 0x04,
    GAMEFILE_WRITE_STRING = 0x08,
    GAMEFILE_CLOSE = 0x0c,
    GAMEFILE_SEEK = 0x10,
    GAMEFILE_TELL = 0x14,
    GAMEFILE_LOAD_IN_SEARCH_PATHS = 0x1c,
    GAMEFILE_GET_PATH = 0x20,
    GAMEFILE_GET_FILE_NAME = 0x24,
    GAMEFILE_GET_EXTENSION = 0x28,
    GAMEFILE_GET_DATA = 0x2c,
    GAMEFILE_GET_SIZE = 0x30,
    GAMEFILE_READ_LINE_STRING = 0x34,
    GAMEFILE_READ_LINE = 0x38,
    GAMEFILE_READ_QUOTED = 0x3c,
    GAMEFILE_REWIND = 0x40,
    GAMEFILE_READ = 0x44,
    GAMEFILE_SAVE_AS = 0x48,
    GAMEFILE_ENCODE = 0x4c,
    GAMEFILE_DELETE_ON_DISK = 0x50,
    GAMEFILE_EXTRACT_TO_DISK = 0x54,
    GAMEFILE_LOAD_INTO_VECTOR = 0x58,
    GAMEFILE_SAVE_LINES = 0x5c,
    GAMEFILE_SAVE_VECTOR = 0x60,
    GAMEFILE_DELETE = 0x64,
};

/* one line of an archive's index, sorted by name */
typedef struct ArchiveEntry {
    char name[0x100];           /* 0x000  stored with the halves of each byte swapped */
    uint32_t offset;            /* 0x100 */
    uint32_t size;              /* 0x104 */
    uint32_t unpacked_size;     /* 0x108 */
} ArchiveEntry;
_Static_assert(sizeof(ArchiveEntry) == 0x10c, "ArchiveEntry");

/* the index of an opened .dat ("KCEJYUGI"), kept in ArchiveCache_List */
typedef struct Archive {
    String path;                /* 0x00 */
    int32_t count;              /* 0x10 */
    OwnedArray entries;         /* 0x14  ArchiveEntry */
} Archive;
_Static_assert(sizeof(Archive) == 0x20, "Archive");
_Static_assert(offsetof(Archive, entries) == 0x14, "Archive.entries");

/* a block of bytes shared like a SharedRef (vtable SharedBuffer_Vtable) */
typedef struct SharedBuffer SharedBuffer;
struct SharedBuffer {
    uint32_t vtbl;              /* 0x00 */
    uint8_t *data;              /* 0x04 */
    uint32_t owns;              /* 0x08 */
    uint32_t size;              /* 0x0c */
    SharedBuffer *next;         /* 0x10 */
    SharedBuffer *prev;         /* 0x14 */
};
_Static_assert(sizeof(SharedBuffer) == 0x18, "SharedBuffer");
