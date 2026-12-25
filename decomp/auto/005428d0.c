#include "../types/game_file.h"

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
