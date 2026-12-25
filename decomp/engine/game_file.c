/* Game files, loose or inside .dat archives */
#include "../types/game_file.h"
#include "../types/net_peer.h"

GAME_FN(0x540dd0, CDECLCALL, uint32_t, SearchPaths_StaticInit, (void)) {
    CALL(SearchPaths_Construct);
    return CALL(SearchPaths_RegisterExit);
}

GAME_FN(0x540de0, CDECLCALL, uint32_t, SearchPaths_Construct, (void)) {
    return CALL(SharedRef_InitStringList, &GameFile_SearchPaths, 0, 0);
}

GAME_FN(0x540df0, CDECLCALL, uint32_t, SearchPaths_RegisterExit, (void)) {
    return CALL(Exit_Register, (void*)AT_SearchPaths_Destroy);
}

/* atexit-style cleanup of the path globals, done only once */
GAME_FN(0x540e00, CDECLCALL, void, SearchPaths_Destroy, (void)) {
    uint8_t flags = Path_ExitGuards;
    if ((flags & 2) == 0) {
        Path_ExitGuards = (uint8_t)(flags | 2);
        CALL(SharedRef_DestructStringList, ADDR(GameFile_SearchPaths));
    }
}

/* constructor: zero-initialises a GameFile; the path's allocator byte gets the top byte of `this` (uninitialised-stack quirk reproduced) */
GAME_FN(0x540e20, THISCALL, uint32_t, GameFile_Construct, (uint32_t self)) {
    GameFile *file = (GameFile *)self;
    file->path.alloc = (uint8_t)(self >> 24);
    file->path.text = NULL;
    file->path.length = 0;
    file->path.room = 0;
    file->vtbl = ADDR(GameFile_Vtable);
    file->handle = 0;
    file->memory = NULL;
    file->size = 0;
    file->data = NULL;
    file->encoded = 0;
    file->temporary = 0;
    file->in_archive = 0;
    file->in_memory = 0;
    file->unpacked_size = 0;
    file->archive_offset = 0;
    return self;
}

GAME_DELETE(0x540e60, GameFile_Delete, GameFile_Destruct)

/* destructor: closes the file, releases the refcounted path text and leaves the base vtable behind */
GAME_FN(0x540e80, THISCALL, void, GameFile_Destruct, (GameFile *self)) {
    char *users;
    char count;
    self->vtbl = ADDR(GameFile_Vtable);
    CALL(GameFile_Close, self);
    if (self->path.text != 0) {
        users = (char *)self->path.text - 1;
        count = *users;
        if (count == 0 || count == (char)-1) {
            CALL(Mem_Free, users);
        } else {
            *users = (char)(count - 1);
        }
    }
    self->path.text = 0;
    self->path.length = 0;
    self->path.room = 0;
    self->vtbl = ADDR(GameFile_BaseVtable);
}

/* installs the base class vtable pointer */
GAME_FN(0x540f00, THISCALL, void, GameFile_DestructBase, (GameFile *file)) {
    file->vtbl = ADDR(GameFile_BaseVtable);
}

/* destructor-style: sets the base vtable pointer, and frees the object when the delete flag is set */
GAME_FN(0x540f10, THISCALL, uint32_t, GameFile_DeleteBase, (GameFile *file, uint32_t flags)) {
    file->vtbl = ADDR(GameFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, file);
    }
    return (uint32_t)file;
}

/* Also frees the loaded data and deletes a temporary copy. */
GAME_FN(0x540f30, THISCALL, uint32_t, GameFile_Close, (GameFile *file)) {
    if (file->handle != 0) {
        uint32_t result = CALL(Crt_FClose, file->handle);
        file->handle = 0;
        return result;
    }
    if (file->in_memory) {
        file->memory = NULL;
        file->size = 0;
        file->data = NULL;
        file->in_memory = 0;
    }
    if (file->memory != NULL) {
        WIN32(GlobalFree, file->memory);
        file->memory = NULL;
        file->size = 0;
        file->data = NULL;
    }
    if (file->temporary) {
        uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, file, 0), GAMEFILE_DELETE_ON_DISK);
        file->temporary = 0;
        CALL_THIS(fn, file, &file->path);
    }
    file->in_archive = 0;
    return 0;
}

/* Deletes the file named by the object's normalized path; returns 1 on deletion failure, 0 on success, or -1 if no path. */
GAME_FN(0x540f90, STDCALL, uint32_t, GameFile_DeleteOnDisk, (String *path)) {
    uint8_t *frame;
    uint32_t text;
    uint32_t name;
    uint32_t deleted;
    uint8_t ref;

    if (path->length == 0) {
        return 0xffffffff;
    }

    frame = (uint8_t *)guest_frame();
    CALL(Path_Normalize, frame, path);

    text = *(uint32_t *)(frame + 4);
    name = text;
    if (name == 0) {
        name = ADDR(String_Empty);
    }

    deleted = WIN32(DeleteFileA, name);

    text = *(uint32_t *)(frame + 4);
    if (text != 0) {
        ref = *(uint8_t *)(text - 1);
        if (ref != 0 && ref != 0xff) {
            *(uint8_t *)(text - 1) = (uint8_t)(ref - 1);
            return (deleted == 0) ? 1 : 0;
        }
        CALL(Mem_Free, text - 1);
    }

    return (deleted == 0) ? 1 : 0;
}

/* Lets go of the one reference a stack std::string holds to its buffer. */
static void ReleaseStackString(String *temp) {
    uint8_t *text = (uint8_t *)temp->text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
}

/* Makes the name point at a real file, writing a temporary one if needed. */
GAME_FN(0x541010, THISCALL, uint32_t, GameFile_ExtractToDisk, (GameFile *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->memory == 0) {
        return 1;
    }

    if (self->in_archive == 0 && self->in_memory == 0) {
        String *temp = (String *)(frame + 0x1c);
        temp->alloc = ORIG_STACK(uint8_t, 0xb);
        temp->text = NULL;
        temp->length = 0;
        temp->room = 0;

        CALL(String_AssignSub, temp, &self->path, 0, String_NoPosition);
        VCALL(self, GAMEFILE_CLOSE);
        CALL(String_AssignSub, &self->path, temp, 0, String_NoPosition);

        ReleaseStackString(temp);
        return 0;
    }

    String *temp = (String *)(frame + 0x0c);
    temp->alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(String_Tidy, temp, 0);

    if (CALL(Path_MakeTempName, temp) != 0) {
        CALL(String_Tidy, temp, 1);
        return 2;
    }
    if (VCALL(self, GAMEFILE_SAVE_AS, temp) != 0) {
        CALL(String_Tidy, temp, 1);
        return 2;
    }

    VCALL(self, GAMEFILE_CLOSE);
    self->temporary = 1;
    CALL(String_AssignSub, &self->path, temp, 0, String_NoPosition);

    ReleaseStackString(temp);
    return 0;
}

/* decrement a shared string header's user count, freeing it when the count is 0 or 0xff */
static void ReleaseStringHeader(uint32_t text) {
    uint8_t count = FIELD(uint8_t, text - 1, 0);
    if (count == 0 || count == 0xff) {
        CALL(Mem_Free, text - 1);
    } else {
        FIELD(uint8_t, text - 1, 0) = (uint8_t)(count - 1);
    }
}

/* opens the path as given, then the path inside each search directory, reporting the last attempt */
GAME_FN(0x541f20, THISCALL, uint32_t, GameFile_OpenInSearchPaths, (GameFile *self, String *path, uint32_t mode)) {
    volatile uint32_t ref[4];   /* the normalized path first, then the shared search-path reference, reread after every call */
    uint32_t dirText[4];        /* "directory/" as a scratch String */
    uint32_t fullPath[4];       /* "directory/path" as a scratch String */
    uint32_t text, opened, node, list, entry, end, next;
    int more;

    text = CALL(Path_Normalize, (uint32_t)ref, path);
    opened = CALL(GameFile_Open, self, text, mode);
    CALL(String_Tidy, (uint32_t)ref, 1);
    if (opened == 0) return 0;

    node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
    list = FIELD(uint32_t, node, 4);
    ref[0] = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, (uint32_t)ref);
    if (list == 0) return opened;

    node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
    node = FIELD(uint32_t, node, 4);
    entry = FIELD(uint32_t, node, 4);
    ref[0] = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, (uint32_t)ref);

    for (;;) {
        node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
        node = FIELD(uint32_t, node, 4);
        end = FIELD(uint32_t, node, 8);
        ref[0] = ADDR(StringListRef_Vtable);
        more = (entry != end);
        next = ref[2];

        /* let go of the borrowed reference, the way its destructor does */
        if (next != 0) {
            if (next == (uint32_t)ref) {
                if (ref[1] != 0) {
                    CALL(StringList_Delete, ref[1], 1);
                }
            } else {
                FIELD(uint32_t, next, 0xc) = ref[3];
                FIELD(uint32_t, ref[3], 8) = ref[2];
            }
            ref[3] = 0;
            ref[2] = 0;
        }
        ref[1] = 0;
        ref[0] = ADDR(BaseRef_Vtable);
        if (!more) return opened;

        text = CALL(String_CopyAppendChar, (uint32_t)dirText, entry, 0x2f);
        text = CALL(String_Concat, (uint32_t)fullPath, text, path);
        opened = CALL(GameFile_Open, self, text, mode);

        if (fullPath[1] != 0) ReleaseStringHeader(fullPath[1]);
        fullPath[1] = 0;
        fullPath[2] = 0;
        fullPath[3] = 0;

        if (dirText[1] != 0) ReleaseStringHeader(dirText[1]);
        dirText[1] = 0;
        dirText[2] = 0;
        dirText[3] = 0;

        if (opened == 0) return 0;
        entry += 0x10;
    }
}

/* Copies the shared list of search directories. */
GAME_FN(0x542140, CDECLCALL, uint32_t *, GameFile_GetSearchPaths, (SharedRef *node)) {
    node->vtbl = ADDR(StringListRef_Vtable);
    if (GameFile_SearchPathsNext != 0) {
        node->next = (SharedRef *)&GameFile_SearchPaths;
        SharedRef *prev = (SharedRef *)GameFile_SearchPathsPrev;
        node->prev = prev;
        prev->next = node;
        node->obj = (void *)GameFile_SearchPathList;
        GameFile_SearchPathsPrev = (uint32_t)node;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = (void *)GameFile_SearchPathList;
    }
    return (uint32_t *)node;
}

/* Writes a string into the file's stream through Output_Printf. */
GAME_FN(0x5421a0, THISCALL, uint32_t, GameFile_WriteString, (GameFile *self, String *string)) {
    uint32_t stream = self->handle;
    if (stream == 0) {
        return 0xffffffff;
    }
    int32_t written = (int32_t)CALL(Output_Printf, stream, STR(0x5eca4c, "%s"), String_Text(string));
    return (uint32_t)(written < 0);
}

/* computes two virtual results, then forwards both plus the argument to a third virtual method */
GAME_FN(0x5421e0, THISCALL, uint32_t, GameFile_SaveAs, (GameFile *self, uint32_t arg)) {
    uint32_t vtbl = *(uint32_t *)self;
    uint32_t size = CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_GET_SIZE), self);
    uint32_t vtbl2 = *(uint32_t *)self;
    uint32_t data = CALL_THIS(*(uint32_t *)(vtbl2 + GAMEFILE_GET_DATA), self);
    return CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_SAVE_DATA), self, arg, data, size);
}

/* The data starts past the YPK1 mark when the file is encoded. */
GAME_FN(0x542210, THISCALL, int32_t, GameFile_GetSize, (GameFile *self)) {
    uint32_t size = self->size;
    if (self->encoded) {
        size -= 4;
    }
    return size;
}

/* Returns the file's data, past the YPK1 mark when it is encoded. */
GAME_FN(0x542220, THISCALL, uint32_t, GameFile_GetData, (GameFile *self)) {
    uint8_t *data = self->memory;
    if (self->encoded != 0) {
        data += 4;
    }
    return (uint32_t)data;
}

/* Wraps the data in the scrambled YPK1 form. */
GAME_FN(0x542230, THISCALL, uint32_t, GameFile_Encode, (GameFile *self)) {
    if (*(uint32_t *)self->data == 0x314b5059) {
        return 1;
    }
    if (self->encoded) {
        return 1;
    }

    uint32_t size = self->size;
    uint32_t total = size + 4;
    uint32_t *block = (uint32_t *)WIN32(GlobalAlloc, 0x10, total + 1);
    uint8_t *bytes = (uint8_t *)block;
    bytes[total] = 0;

    for (uint32_t i = 0; i < size; i++) {
        uint8_t c = self->memory[i];
        bytes[i + 4] = (uint8_t)(((c & 0x0f) << 4) + (c >> 4)) ^ 0xcc;
    }

    *block = 0x314b5059;
    VCALL(self, GAMEFILE_CLOSE);

    self->memory = bytes;
    self->data = (uint8_t *)block;
    self->size = total;
    self->encoded = 0;
    return 0;
}

/* runs ArchiveCache_Construct, then tail-calls ArchiveCache_RegisterExit */
GAME_FN(0x542830, CDECLCALL, uint32_t, ArchiveCache_StaticInit, (void)) {
    CALL(ArchiveCache_Construct);
    return CALL(ArchiveCache_RegisterExit);
}

/* thunk: calls the routine at Vector_Construct as thiscall on the global object at ArchiveCache_List */
GAME_FN(0x542840, CDECLCALL, uint32_t, ArchiveCache_Construct, (void)) {
    return CALL(Vector_Construct, &ArchiveCache_List);
}

/* registers a callback at ArchiveCache_Destroy with the handler at Exit_Register */
GAME_FN(0x542850, CDECLCALL, uint32_t, ArchiveCache_RegisterExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ArchiveCache_Destroy);
}

/* tail-calls a method on the global object at ArchiveCache_List */
GAME_FN(0x542860, CDECLCALL, uint32_t, ArchiveCache_Destroy, (void)) {
    return CALL(Vector_DestroyAll, &ArchiveCache_List);
}

/* From the current position. */
GAME_FN(0x542870, THISCALL, uint32_t, GameFile_Seek, (GameFile *self, uint32_t offset)) {
    if (self->handle == 0) {
        return 0;
    }
    return CALL(Crt_FSeek, self->handle, offset, 1);
}

/* the file's position, minus where this file starts in its archive */
GAME_FN(0x542890, THISCALL, int32_t, GameFile_Tell, (GameFile *self)) {
    if (self->handle == 0) {
        return 0;
    }
    return (int32_t)CALL(Crt_FTell, self->handle) - (int32_t)self->archive_offset;
}

/* closes the open file (if any) and clears the handle; returns the close call's result, or 0 */
GAME_FN(0x5428b0, THISCALL, uint32_t, GameFile_CloseHandle, (GameFile *self)) {
    if (self->handle == 0) {
        return 0;
    }
    uint32_t result = CALL(Crt_FClose, self->handle);
    self->handle = 0;
    return result;
}

/* a 32-bit member of an object held by its address */
#define MEMBER(object, type, member) (*(volatile uint32_t *)((object) + offsetof(type, member)))

static int CompareText(uint32_t a, uint32_t b) {
    for (;;) {
        uint8_t x = *(volatile uint8_t *)a, y = *(volatile uint8_t *)b;
        if (x != y)
            return x < y ? -1 : 1;
        if (x == 0)
            return 0;
        a++;
        b++;
    }
}

static uint32_t TextLength(uint32_t text) {
    uint32_t n = 0;
    while (*(volatile uint8_t *)(text + n))
        n++;
    return n;
}

static void DropText(uint32_t text) {
    if (text) {
        uint8_t users = *(volatile uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *(volatile uint8_t *)(text - 1) = users - 1;
    }
}

/* Opens a file of the game: "!address,size" in memory, a file on disk, or an entry of a .dat archive named
 * after one of the directories of the path. */
GAME_FN(0x5428d0, THISCALL, uint32_t, GameFile_Open,
        (volatile GameFile *self, const volatile String *name, const volatile String *mode)) {
    volatile String directory, member, normalized, parent, temp, tail;
    volatile uint8_t mark[12];
    volatile uint32_t count;
    volatile OwnedArray block;
    volatile SharedRef ref;

    uint8_t allocator;
    uint32_t seen_mark, text, path, spec, result, handle, archive, entries, found, wanted, length, dot, at, npos;
    int32_t lo, hi, mid, order, i;

    if (name->length == 0)
        return 0xffffffff;
    seen_mark = 0;
    count = 0;
    npos = String_NoPosition;
    CALL(String_AssignSub, &self->path, name, 0, npos);
    VCALL(self, GAMEFILE_CLOSE);
    text = (uint32_t)name->text;
    path = text ? text : ADDR(String_Empty);
    if (*(volatile char *)path == '!') {
        spec = text ? text : ADDR(String_Empty);
        if ((int32_t)CALL(Crt_ScanString, spec, STR(0x5eca64, "!%x,%x"), &self->memory, &self->size) != 2)
            return 6;
        self->unpacked_size = self->size;
        self->data = self->memory;
        self->in_memory = 1;
        return 0;
    }
    allocator = ORIG_STACK(uint8_t, 0x17);   /* the original copies this never-written byte (an empty std::allocator) */
    self->in_memory = 0;
    normalized.alloc = allocator;
    CALL(String_Tidy, &normalized, 0);
    result = CALL(Path_Normalize, &temp, name);
    path = MEMBER(result, String, text);
    if (path == 0)
        path = ADDR(String_Empty);
    length = TextLength(path);
    CALL(String_AssignN, &normalized, path, length);
    CALL(String_Tidy, &temp, 1);
    text = (uint32_t)mode->text;
    if (text == 0)
        text = ADDR(String_Empty);
    path = (uint32_t)name->text;
    if (path == 0)
        path = ADDR(String_Empty);
    handle = CALL(Crt_FOpen, path, text);
    self->handle = handle;
    if (handle != 0) {
        CALL(Crt_FSeek, handle, 0, 2);
        result = CALL(Crt_FTell, self->handle);
        self->size = result;
        CALL(Crt_FSeek, self->handle, 0, 0);
        if (self->size == 0xffffffff) {
            self->size = 0;
            CALL(GameFile_CloseHandle, self);
            DropText((uint32_t)normalized.text);
            return 2;
        }
        self->unpacked_size = self->size;
        self->archive_offset = 0;
        DropText((uint32_t)normalized.text);
        return 0;
    }

    member.alloc = normalized.alloc;
    CALL(String_Tidy, &member, 0);
    CALL(String_AssignSub, &member, &normalized, 0, npos);
    directory.alloc = normalized.alloc;
    CALL(String_Tidy, &directory, 0);
    CALL(String_AssignSub, &directory, &normalized, 0, npos);

    /* walks up the path until <directory>.dat opens and holds the rest of it */
next_directory:
    CALL(Path_StripFileName, &directory);
    parent.alloc = directory.alloc;
    CALL(String_Tidy, &parent, 0);
    CALL(String_AssignSub, &parent, &directory, 0, npos);
    CALL(Path_StripFileName, &parent);
    text = (uint32_t)directory.text;
    if (text == 0)
        text = ADDR(String_Empty);
    result = CALL(String_CompareSub, &parent, 0, parent.length, text, directory.length);
    if (result == 0) {
        CALL(String_Tidy, &parent, 1);
        CALL(String_Tidy, &directory, 1);
        CALL(String_Tidy, &member, 1);
        CALL(String_Tidy, &normalized, 1);
        return 1;
    }
    CALL(String_Tidy, &parent, 1);
    result = CALL(String_Substr, &normalized, &tail, directory.length, normalized.length - directory.length);
    CALL(String_AssignSub, &member, result, 0, npos);
    CALL(String_Tidy, &tail, 1);
    at = directory.length - 1;
    if (directory.length < at || (uint32_t)directory.text == 0) {
        dot = ADDR(String_Empty);
    } else {
        CALL(String_Freeze, &directory);
        dot = (uint32_t)directory.text + at;
    }
    *(volatile uint8_t *)dot = 0x2e;
    length = TextLength(STR(0x5eca60, "dat"));
    CALL(String_AppendN, &directory, STR(0x5eca60, "dat"), length);
    text = (uint32_t)mode->text;
    if (text == 0)
        text = ADDR(String_Empty);
    path = (uint32_t)directory.text;
    if (path == 0)
        path = ADDR(String_Empty);
    handle = CALL(Crt_FOpen, path, text);
    self->handle = handle;
    if (handle == 0)
        goto next_directory;

    CALL(String_MakeLower, &directory);
    at = ArchiveCache_First;
    if (at != ArchiveCache_Last) {
        do {
            uint32_t cached = MEMBER(at, SharedRef, obj);
            text = (uint32_t)directory.text;
            if (text == 0)
                text = ADDR(String_Empty);
            result = CALL(String_CompareSub, cached, 0, MEMBER(cached, Archive, path.length), text, directory.length);
            if (result == 0) {
                archive = MEMBER(at, SharedRef, obj);
                seen_mark = 3;
                count = MEMBER(archive, Archive, count);
                goto search;
            }
            at += sizeof(SharedRef);
        } while (at != ArchiveCache_Last);
    }
    mark[8] = 0;
    result = CALL(Crt_FRead, (uint32_t)mark, 8, 1, self->handle);
    if (result == 0) {
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
    if (CompareText((uint32_t)mark, STR(0x5ec9e8, "KCEJYUGI")) == 0) {
        seen_mark = 3;
    } else if (seen_mark == 0) {
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
    result = CALL(Crt_FRead, (uint32_t)&count, 4, 1, self->handle);
    if (result == 0) {
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
    archive = CALL(Mem_Alloc, sizeof(Archive));
    if (archive != 0) {
        ((volatile Archive *)archive)->path.alloc = allocator;
        CALL(String_Tidy, archive, 0);
        MEMBER(archive, Archive, entries.vtbl) = ADDR(OwnedArray_ArchiveEntryVtable);
        MEMBER(archive, Archive, entries.data) = 0;
        *(volatile uint8_t *)(archive + offsetof(Archive, entries.owns)) = 0;
    } else {
        archive = 0;
    }
    CALL(String_AssignSub, archive, &directory, 0, npos);
    MEMBER(archive, Archive, count) = count;
    result = CALL(Mem_Alloc, count * sizeof(ArchiveEntry));
    block.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    block.data = (void *)result;
    block.owns = 1;
    CALL(OwnedArray_MoveFrom, archive + offsetof(Archive, entries), &block);
    block.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    CALL(AutoArray_Free, &block);
    result = CALL(Crt_FRead, MEMBER(archive, Archive, entries.data), count * sizeof(ArchiveEntry), 1, self->handle);
    if (result == 0) {
        if (archive != 0) {
            MEMBER(archive, Archive, entries.vtbl) = ADDR(OwnedArray_ArchiveEntryVtable);
            CALL(AutoArray_Free, archive + offsetof(Archive, entries));
            CALL(String_Tidy, archive, 1);
            CALL(Mem_Free, archive);
        }
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
    i = 0;
    if (0 < (int32_t)count) {
        uint32_t offset = 0;
        do {
            CALL(String_SwapNibbles, offset + MEMBER(archive, Archive, entries.data));
            i++;
            offset += sizeof(ArchiveEntry);
        } while (i < (int32_t)count);
    }
    ref.obj = 0;
    ref.vtbl = ADDR(ArchiveRef_Vtable);
    ref.prev = 0;
    ref.next = 0;
    CALL(SharedRef_Set, &ref, archive);
    CALL(Vector_InsertArchive, ADDR(ArchiveCache_List), ArchiveCache_Last, &ref);
    CALL(SharedRef_DestructArchive, &ref);

search:
    CALL(String_MakeLower, &member);
    lo = 0;
    hi = (int32_t)count - 1;
    if (hi > 0) {
        entries = MEMBER(archive, Archive, entries.data);
        do {
            mid = (hi + lo) / 2;
            wanted = (uint32_t)member.text;
            if (wanted == 0)
                wanted = ADDR(String_Empty);
            order = CompareText(entries + mid * sizeof(ArchiveEntry), wanted);
            if (order < 0) {
                lo = mid + 1;
            } else if (order == 0) {
                found = entries + mid * sizeof(ArchiveEntry);
                goto hit;
            } else {
                hi = mid;
            }
        } while (lo < hi);
    }
    wanted = (uint32_t)member.text;
    if (wanted == 0)
        wanted = ADDR(String_Empty);
    found = MEMBER(archive, Archive, entries.data) + lo * sizeof(ArchiveEntry);
    if (CompareText(found, wanted) != 0) {
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
hit:
    self->size = MEMBER(found, ArchiveEntry, size);
    self->unpacked_size = MEMBER(found, ArchiveEntry, unpacked_size);
    self->archive_offset = MEMBER(found, ArchiveEntry, offset);
    self->in_archive = 1;
    result = CALL(Crt_FSeek, self->handle, self->archive_offset, 0);
    if (result != 0) {
        CALL(GameFile_CloseHandle, self);
        goto next_directory;
    }
    DropText((uint32_t)directory.text);
    directory.text = 0;
    directory.length = 0;
    directory.room = 0;
    DropText((uint32_t)member.text);
    member.text = 0;
    member.length = 0;
    member.room = 0;
    DropText((uint32_t)normalized.text);
    return 0;
}

/* tries the name as is, then again with each search path of GameFile_SearchPathList prefixed; 0 as soon as one load fails */
GAME_FN(0x543170, THISCALL, uint32_t, GameFile_LoadInSearchPaths, (GameFile *self, uint32_t name)) {
    String fullPath;
    String dirPath;
    String *searchPath;
    uint32_t res;
    uint32_t withSlash;
    uint32_t full;
    uint8_t *text;
    uint8_t users;

    res = CALL(GameFile_Load, self, name);
    if (res == 0) return 0;
    if (GameFile_SearchPathList == 0) return res;
    searchPath = (String *)FIELD(uint32_t, GameFile_SearchPathList, 4);
    if (searchPath == (String *)FIELD(uint32_t, GameFile_SearchPathList, 8)) return res;
    do {
        withSlash = CALL(String_CopyAppendChar, &dirPath, searchPath, '/');
        full = CALL(String_Concat, &fullPath, withSlash, name);
        res = CALL(GameFile_Load, self, full);

        text = (uint8_t *)fullPath.text;
        if (text != 0) {
            users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
        fullPath.text = 0;
        fullPath.length = 0;
        fullPath.room = 0;

        text = (uint8_t *)dirPath.text;
        if (text != 0) {
            users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
        dirPath.text = 0;
        dirPath.length = 0;
        dirPath.room = 0;

        if (res == 0) return 0;
        searchPath++;
    } while (searchPath != (String *)FIELD(uint32_t, GameFile_SearchPathList, 8));
    return res;
}

/* Reads the whole file, unpacking LZSS and YPK1. */
GAME_FN(0x543290, THISCALL, uint32_t, GameFile_Load, (GameFile *self, uint32_t name)) {
    String mode;
    Packet packed;
    uint8_t lzss[0xd42c];

    CALL(String_Tidy, &mode, 0);
    const uint8_t *text = (const uint8_t *)STR(0x5ec944, "rb");
    uint32_t len = 0;
    while (text[len] != 0)
        len++;
    if ((uint8_t)CALL(String_Reserve, &mode, len, 1) != 0) {
        uint8_t *to = (uint8_t *)mode.text;
        for (uint32_t i = 0; i < len; i++)
            to[i] = text[i];
        mode.length = len;
        ((uint8_t *)mode.text)[len] = 0;
    }

    uint32_t result = CALL(GameFile_Open, self, name, &mode);
    CALL(String_Tidy, &mode, 1);
    if (result != 0)
        return result;

    if (self->in_memory == 0) {
        uint32_t memory = WIN32(GlobalAlloc, 0x10, self->size + 1);
        self->memory = (uint8_t *)memory;
        if (memory == 0) {
            VCALL(self, GAMEFILE_CLOSE);
            return 3;
        }
        ((uint8_t *)memory)[self->size] = 0;
        uint32_t unpacked = self->unpacked_size;
        if (self->size == unpacked) {
            VCALL(self, GAMEFILE_READ, self->memory, unpacked);
        } else {
            packed.vtbl = ADDR(Packet_Vtable);
            packed.owned = 0;
            packed.next = 0;
            packed.prev = 0;
            packed.data = 0;
            packed.size = 0;
            uint32_t data = CALL(Mem_Alloc, unpacked);
            packed.next = &packed;
            packed.prev = &packed;
            packed.data = (uint8_t *)data;
            packed.owned = 1;
            packed.size = unpacked;
            VCALL(self, GAMEFILE_READ, data, self->unpacked_size);
            CALL(Lzss_Decompress, lzss, packed.data, &self->memory, self->size, 0);

            Packet *next = packed.next;
            packed.vtbl = ADDR(Packet_Vtable);
            if (next != 0) {
                if (next == &packed) {
                    CALL(Mem_Free, packed.data);
                } else {
                    next->prev = packed.prev;
                    packed.prev->next = packed.next;
                }
                packed.prev = 0;
                packed.next = 0;
            }
            packed.data = 0;
            packed.size = 0;
            packed.vtbl = ADDR(PacketBase_Vtable);
        }
    }

    if (CALL(GameFile_CloseHandle, self) != 0) {
        VCALL(self, GAMEFILE_CLOSE);
        return 5;
    }

    uint8_t *start = self->memory;
    if (*(uint32_t *)start == 0x314b5059) {
        uint32_t i = 4;
        self->encoded = 1;
        if (self->size > i) {
            do {
                uint8_t *at = self->memory + i;
                uint8_t byte = *at;
                i++;
                *at = (uint8_t)((uint8_t)((byte & 0xf) << 4) + (uint8_t)(byte >> 4)) ^ 0xcc;
            } while (i < self->size);
        }
        start = self->memory + 4;
    } else {
        self->encoded = 0;
    }
    self->data = start;
    return 0;
}

/* lets go of the shared text that Path_Normalize left behind */
static void ReleaseText(char *text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t ref = *users;
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(ref - 1);
        }
    }
}

/* resolves path, opens the file for writing (truncate an existing one, otherwise create it), writes size bytes of data, closes it */
GAME_FN(0x543500, STDCALL, uint32_t, GameFile_SaveData, (String *path, void *data, uint32_t size)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    String *normalized = (String *)(frame + 0xc);
    String *result;
    char *text;
    uint32_t file;

    result = (String *)CALL(Path_Normalize, normalized, path);
    text = result->text;
    if (text == 0) text = (char *)ADDR(String_Empty);
    file = WIN32(CreateFileA, text, 0x40000000, 0, 0, 5, 0x80, 0);
    ReleaseText(normalized->text);

    if (file == 0xffffffff) {
        result = (String *)CALL(Path_Normalize, normalized, path);
        text = result->text;
        if (text == 0) text = (char *)ADDR(String_Empty);
        file = WIN32(CreateFileA, text, 0x40000000, 0, 0, 1, 0x80, 0);
        ReleaseText(normalized->text);
        if (file == 0xffffffff)
            return 1;
    }

    uint32_t *written = (uint32_t *)(frame + 0x20);
    *written = 0;
    if (WIN32(WriteFile, file, data, size, written, 0) == 0) {
        WIN32(CloseHandle, file);
        return 2;
    }
    return (WIN32(CloseHandle, file) != 0) ? 0 : 3;
}

/* copies the file's path into dest, capped at String_NoPosition characters, sharing the text buffer when the whole path fits */
GAME_FN(0x543630, THISCALL, String *, GameFile_GetPath, (GameFile *self, String *dest)) {
    String *source = &self->path;

    dest->alloc = source->alloc;
    dest->text = NULL;
    dest->length = 0;
    dest->room = 0;

    uint32_t length = source->length;
    uint32_t limit = String_NoPosition;
    uint32_t count = limit < length ? limit : length;

    if (dest == source) {
        if (count != 0)
            CALL(String_ThrowOutOfRange);

        CALL(Str_Unshare, dest);

        uint32_t rest = dest->length - count;
        uint32_t keep = rest < limit ? rest : limit;

        if (keep != 0) {
            char *text = dest->text;
            CALL(Mem_MoveBytes, text + count, text + count + keep, rest - keep);

            uint32_t size = dest->length - keep;
            if ((uint8_t)CALL(String_Reserve, dest, size, 0))
                CALL(String_SetLength, dest, size);
        }

        CALL(Str_Unshare, dest);
        return dest;
    }

    if (count != 0 && count == length) {
        char *text = (char *)String_Text(source);
        if (*(uint8_t *)(text - 1) < 0xfe) {
            CALL(String_Tidy, dest, 1);

            text = (char *)String_Text(source);
            dest->text = text;
            dest->length = source->length;
            dest->room = source->room;
            ++*(uint8_t *)(text - 1);
            return dest;
        }
    }

    if ((uint8_t)CALL(String_Reserve, dest, count, 1)) {
        const char *text = String_Text(source);
        uint8_t *out = (uint8_t *)dest->text;
        for (uint32_t i = 0; i < count; i++)
            out[i] = text[i];

        dest->length = count;
        dest->text[count] = 0;
    }

    return dest;
}

/* seeks the file handle back to the file's start and refreshes the cached data pointer */
GAME_FN(0x543760, THISCALL, void, GameFile_Rewind, (GameFile *self)) {
    if (self->handle != 0)
        CALL(Crt_FSeek, self->handle, self->archive_offset, 0);
    self->data = (uint8_t *)VCALL(self, GAMEFILE_GET_DATA);
}

/* reads a line from an in-memory text buffer into dst (max size-1 chars);
 * returns 0 on line end, 1 at EOF, 2 if truncated, 3 if no cursor */
GAME_FN(0x543790, THISCALL, uint32_t, GameFile_ReadLine, (GameFile *self, char *dst, int32_t size))
{
    char *cursor = (char *)self->data;
    if (cursor == NULL)
        return 3;
    if ((uint32_t)cursor >= (uint32_t)self->memory + self->size)
        return 1;

    int32_t count = 0;
    int32_t limit = size - 1;
    if (limit > 0) {
        do {
            char *read = (char *)self->data;
            char c = *read;
            if ((c == '\r' && read[1] == '\n') ||
                (uint32_t)read >= (uint32_t)self->memory + self->size) {
                *dst = '\0';
                self->data = self->data + 2;
                return 0;
            }
            *dst = c;
            dst++;
            count++;
            self->data = self->data + 1;
        } while (count < limit);
    }
    *dst = '\0';
    return 2;
}

/* the copy the compiler wrote out: whole words first, then the rest */
static void CopyBytes(uint32_t dst_addr, uint32_t src_addr, uint32_t n) {
    uint8_t *d = (uint8_t *)(uintptr_t)dst_addr;
    const uint8_t *s = (const uint8_t *)(uintptr_t)src_addr;
    uint32_t dw = n >> 2;
    while (dw != 0) {
        uint32_t w = (uint32_t)s[0]
                   | ((uint32_t)s[1] << 8)
                   | ((uint32_t)s[2] << 16)
                   | ((uint32_t)s[3] << 24);
        d[0] = (uint8_t)w;
        d[1] = (uint8_t)(w >> 8);
        d[2] = (uint8_t)(w >> 16);
        d[3] = (uint8_t)(w >> 24);
        s += 4;
        d += 4;
        dw--;
    }
    uint32_t rem = n & 3;
    while (rem != 0) {
        *d++ = *s++;
        rem--;
    }
}

/* Reads the next CRLF line of the file into out. 3: nothing loaded, 1: at the end. */
GAME_FN(0x543820, THISCALL, uint32_t, GameFile_ReadLineString, (GameFile *self, String *out)) {
    uint32_t at = (uint32_t)self->data;
    if (at == 0)
        return 3;
    uint32_t end = self->size + (uint32_t)self->memory;
    if (at >= end)
        return 1;

    uint32_t count = 0;
    for (;;) {
        uint8_t *next = self->data;
        if (next[0] == '\r' && next[1] == '\n') {
            break;
        }
        if ((uint32_t)self->data >= end)
            break;
        self->data = self->data + 1;
        count++;
    }

    uint32_t line = CALL(Mem_Alloc, count + 1);
    uint32_t src = (uint32_t)self->data - count;
    CopyBytes(line, src, count);
    *(uint8_t *)(line + count) = 0;

    uint32_t length = 0;
    while (((uint8_t *)line)[length] != 0)
        length++;

    if (length > 0xfffffffd)
        CALL(String_ThrowLengthError);

    uint32_t text = (uint32_t)out->text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users != 0 && users != 0xff) {
            if (length == 0) {
                *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
                String_Reset(out);
                goto cleanup;
            }
            goto do_resize;
        }
    }

    if (length == 0) {
        CALL(String_Tidy, out, 1);
        goto cleanup;
    }
    if (out->room > 0x1f || out->room < length) {
        CALL(String_Tidy, out, 1);
        goto do_resize;
    }
    goto do_copy;

do_resize:
    CALL(String_Grow, out, length);
do_copy:
    {
        uint32_t dst = (uint32_t)out->text;
        CopyBytes(dst, line, length);
        out->length = length;
        *(uint8_t *)(dst + length) = 0;
    }

cleanup:
    CALL(Mem_Free, line);
    self->data = self->data + 2;
    return 0;
}

/* reads lines from a stream (vtable+0x38) into a pool buffer, appending until a line
   ends in '"', then copies/strips the quoted text into out; returns 0 on success, 1 on END/failure */
GAME_FN(0x543960, THISCALL, uint32_t, GameFile_ReadQuoted, (GameFile *self, char *out, uint32_t size)) {
    SharedBuffer buffer;
    uint32_t append;   /* lstrcpyA for the first piece, lstrcatA afterwards */
    uint32_t piece;    /* what to append: the first line without its quote, then each whole line */
    uint32_t vtbl;

    buffer.data = NULL;
    buffer.owns = 0;
    buffer.size = 0;
    buffer.next = NULL;
    buffer.prev = NULL;
    buffer.vtbl = ADDR(SharedBuffer_Vtable);
    CALL(SharedBuffer_Release, &buffer);

    buffer.size = size;
    buffer.data = (uint8_t *)CALL(Mem_Alloc, size);
    buffer.owns = 1;
    buffer.prev = &buffer;
    buffer.next = &buffer;
    WIN32(lstrcpyA, out, (const char *)ADDR(String_Blank));

    vtbl = *(uint32_t *)self;
    if (CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_READ_LINE), self, buffer.data, 0x100) != 0) {
        buffer.vtbl = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &buffer);
        return 1;
    }
    if (WIN32(lstrcmpA, buffer.data, (const char *)STR(0x5eca6c, "\"END\"")) == 0) {
        buffer.vtbl = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &buffer);
        return 1;
    }

    /* the first line goes to out without its opening quote */
    append = (uint32_t)IMPORT(lstrcpyA);
    piece = (uint32_t)(buffer.data + 1);

    for (;;) {
        uint32_t len;
        uint8_t last;

        CALL_STD(append, out, (const char *)piece);

        len = 0;
        while (out[len] != '\0')
            len++;
        last = out[len - 1];

        if (last == '"') {
            uint32_t length = WIN32(lstrlenA, out);
            out[length - 1] = '\0';

            /* drop the buffer: free it when nothing else uses it, else take it out of the sharing ring */
            {
                SharedBuffer *next = buffer.next;
                buffer.vtbl = ADDR(SharedBuffer_Vtable);
                if (next != NULL) {
                    if (next == &buffer) {
                        CALL(Mem_Free, buffer.data);
                    } else {
                        next->prev = buffer.prev;
                        buffer.prev->next = buffer.next;
                    }
                }
            }
            return 0;
        }

        vtbl = *(uint32_t *)self;
        if (CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_READ_LINE), self, buffer.data, 0x100) != 0) {
            SharedBuffer *next = buffer.next;
            buffer.vtbl = ADDR(SharedBuffer_Vtable);
            if (next != NULL) {
                if (next == &buffer) {
                    CALL(Mem_Free, buffer.data);
                    return 1;
                }
                next->prev = buffer.prev;
                buffer.prev->next = buffer.next;
            }
            return 1;
        }

        append = (uint32_t)IMPORT(lstrcatA);
        CALL_STD(append, out, (const char *)ADDR(Text_Newline));
        piece = (uint32_t)buffer.data;
    }
}

typedef struct Reader Reader;

struct Reader {
    uint32_t *vtable;   /* 0x00 */
    uint32_t buffer;    /* 0x04 */
    uint32_t field_08;  /* 0x08 */
    uint32_t field_0c;  /* 0x0c */
    uint32_t pos;       /* 0x10 */
    uint32_t pad_14[5]; /* 0x14 */
    uint32_t capacity;  /* 0x28 */
};
_Static_assert(offsetof(Reader, vtable) == 0x00 &&
               offsetof(Reader, buffer) == 0x04 &&
               offsetof(Reader, field_08) == 0x08 &&
               offsetof(Reader, field_0c) == 0x0c &&
               offsetof(Reader, pos) == 0x10 &&
               offsetof(Reader, capacity) == 0x28, "Reader");

/* Reads len bytes from this reader into dst, with stream-buffer fallback. */
GAME_FN(0x543b30, THISCALL, uint32_t, GameFile_Read, (Reader *self, void *dst, uint32_t len)) {
    if (self->buffer != 0) {
        uint32_t file_pos = CALL_THIS(self->vtable[5], self);
        if ((uint32_t)(file_pos + len) <= self->capacity) {
            return CALL(Crt_FRead, dst, 1, len, self->buffer);
        } else {
            uint32_t file = self->buffer;
            uint32_t file_pos2 = CALL_THIS(self->vtable[5], self);
            uint32_t remaining = self->capacity - file_pos2;
            return CALL(Crt_FRead, dst, 1, remaining, file);
        }
    }

    {
        uint32_t memory_pos = self->pos;
        if (memory_pos == 0) {
            return 2;
        }
        if (memory_pos >= (uint32_t)(self->field_0c + self->field_08)) {
            return 1;
        }

        volatile uint32_t *src_word = (volatile uint32_t *)(void *)(uint32_t)memory_pos;
        volatile uint32_t *dst_word = (volatile uint32_t *)dst;
        uint32_t words = len >> 2;
        while (words != 0) {
            *dst_word = *src_word;
            dst_word++;
            src_word++;
            words--;
        }

        volatile uint8_t *src_byte = (volatile uint8_t *)src_word;
        volatile uint8_t *dst_byte = (volatile uint8_t *)dst_word;
        uint32_t bytes = len & 3;
        while (bytes != 0) {
            *dst_byte = *src_byte;
            dst_byte++;
            src_byte++;
            bytes--;
        }

        *(volatile uint32_t *)&self->pos = *(volatile uint32_t *)&self->pos + len;
        return 0;
    }
}

/* Loads the file into memory (slot GAMEFILE_LOAD_IN_SEARCH_PATHS), then copies its data (slot
 * GAMEFILE_GET_DATA) into a vector sized to the length from slot GAMEFILE_GET_SIZE; returns 0 on
 * success, else the nonzero result of the load */
GAME_FN(0x543be0, THISCALL, uint32_t, GameFile_LoadIntoVector, (void *self, uint32_t param, Vector *vec)) {
    uint32_t error = VCALL(self, GAMEFILE_LOAD_IN_SEARCH_PATHS, param);
    if (error != 0) {
        return error;
    }
    uint32_t count = VCALL(self, GAMEFILE_GET_SIZE);
    uint8_t fill = 0;
    uint32_t first = (uint32_t)vec->first;
    uint32_t size;
    if (first == 0) {
        size = 0;
    } else {
        size = (uint32_t)vec->last - first;
    }
    if (size < count) {
        uint32_t cur = (first == 0) ? 0 : (uint32_t)vec->last - first;
        CALL(Vector_InsertBytes, vec, vec->last, count - cur, &fill);
    } else if (first != 0) {
        uint32_t end = (uint32_t)vec->last;
        if (count < end - first) {
            vec->last = (uint8_t *)(first + count);
        }
    }
    uint8_t *dst = vec->first;
    uint8_t *src = (uint8_t *)VCALL(self, GAMEFILE_GET_DATA);
    for (uint32_t i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    return 0;
}

/* Writes a vector's contents to the file. */
GAME_FN(0x543ca0, THISCALL, uint32_t, GameFile_SaveVector, (void *self, uint32_t param, Vector *vec)) {
    uint32_t first = (uint32_t)vec->first;
    uint32_t length = (first != 0) ? (uint32_t)(vec->last - vec->first) : 0;
    return VCALL(self, GAMEFILE_SAVE_DATA, param, first, length);
}

/* Writes each line's text to the file named by path; 1 if it can't be opened, 2 if a write fails */
GAME_FN(0x543ce0, STDCALL, uint32_t, GameFile_SaveLines, (String *path, Vector *lines)) {
    int32_t count;
    uint8_t *entry = lines->first;

    if (entry == NULL)
        count = 0;
    else
        count = (int32_t)(lines->last - entry) >> 4;

    uint32_t handle = CALL(Crt_FOpen, String_Text(path), ADDR(GameFile_WriteMode));
    if (handle == 0)
        return 1;

    if (count > 0) {
        int32_t i = 0;
        uint32_t offset = 0;
        do {
            uint32_t text = FIELD(uint32_t, entry + offset, 4);
            if (text == 0)
                text = ADDR(String_Empty);

            if ((int32_t)CALL(Output_Printf, handle, text) < 0)
                return 2;

            i++;
            offset += 0x10;
        } while (i < count);
    }

    CALL(Crt_FClose, handle);
    return 0;
}

/* Frees the archive's entry array and releases its path string */
GAME_FN(0x543f00, THISCALL, void, Archive_Destruct, (Archive *self)) {
    self->entries.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    uint8_t *data = self->entries.data;
    if (data != NULL && self->entries.owns != 0) {
        CALL(Mem_Free, data);
        self->entries.owns = 0;
    }
    self->entries.data = NULL;

    char *text = self->path.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = count - 1;
            self->path.text = NULL;
            self->path.length = 0;
            self->path.room = 0;
            return;
        }
        CALL(Mem_Free, users);
    }
    self->path.text = NULL;
    self->path.length = 0;
    self->path.room = 0;
}
