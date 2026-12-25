/* Named assets loaded on demand, aged out */
#include "../types/game_file.h"

GAME_EMPTY_INIT(0x5494c0, AssetList_StaticInit1)
GAME_EMPTY_INIT(0x5494f0, AssetList_StaticInit2)

/* initializes an object's embedded members and allocates its shared tag object */
GAME_FN(0x549520, THISCALL, uint32_t *, AssetList_Construct, (AssetList *self)) {
    self->loaded.vtbl = ADDR(OwnedArray_MusicVtable);
    self->loaded.data = NULL;
    self->loaded.owns = 0;

    self->priority.vtbl = ADDR(IntArray_Vtable);
    self->priority.data = NULL;
    self->priority.owns = 0;

    self->age.vtbl = ADDR(IntArray_Vtable);
    self->age.data = NULL;
    self->age.owns = 0;

    self->file_entries.vtbl = ADDR(EntryArray_Vtable);
    self->file_entries.data = NULL;
    self->file_entries.owns = 0;

    self->file_names.vtbl = ADDR(NameArray_Vtable);
    self->file_names.data = NULL;
    self->file_names.owns = 0;

    self->tag.vtbl = ADDR(ImageRef_Vtable);
    self->tag.obj = NULL;
    self->tag.next = NULL;
    self->tag.prev = NULL;

    self->vtbl = ADDR(AssetList_Vtable);
    self->count = 0;
    self->can_refill = 1;

    uint32_t tag_object = CALL(Mem_Alloc, 4);
    if (tag_object != 0) {
        *(uint32_t *)tag_object = ADDR(AssetListTag_Vtable);
    }

    VCALL(&self->tag, 0x04);

    if (tag_object != 0) {
        self->tag.obj = (void *)tag_object;
        self->tag.prev = &self->tag;
        self->tag.next = &self->tag;
    }

    return (uint32_t *)self;
}

/* scalar deleting destructor: installs vtable, optionally frees the object */
GAME_FN(0x5495f0, THISCALL, uint32_t *, AssetListTag_Delete, (uint32_t *self, uint8_t flags)) {
    self[0] = ADDR(AssetListTag_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}

GAME_DELETE(0x549610, AssetList_Delete, AssetList_Destruct)

/* volatile accesses, kept because the shared ref ring is read and written in a fixed order */
static uint32_t Load32Volatile(const void *p) {
    return *(const volatile uint32_t *)p;
}

static void Store32Volatile(void *p, uint32_t value) {
    *(volatile uint32_t *)p = value;
}

/* frees an owned array's buffer if it owns one and clears the pointer, resetting its vtable */
static void AssetList_ClearArray(OwnedArray *array, uint32_t vtable, int is_strings) {
    void *data = array->data;
    array->vtbl = vtable;
    if (data != NULL && array->owns) {
        if (is_strings)
            CALL(String_DeleteArray, data, 3);
        else
            CALL(Mem_Free, data);
        array->owns = 0;
    }
    array->data = NULL;
}

/* destructor: resets vtables and releases the owned buffers and shared ref in reverse order */
GAME_FN(0x549630, THISCALL, void, AssetList_Destruct, (AssetList *self)) {
    self->vtbl = ADDR(AssetList_Vtable);
    CALL(AssetList_FreeArrays, self);

    SharedRef *ref = &self->tag;
    ref->vtbl = ADDR(ImageRef_Vtable);
    SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            Store32Volatile(&next->prev, (uint32_t)prev);
            prev = (SharedRef *)Load32Volatile(&ref->prev);
            next = (SharedRef *)Load32Volatile(&ref->next);
            Store32Volatile(&prev->next, (uint32_t)next);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);

    AssetList_ClearArray(&self->file_names, ADDR(NameArray_Vtable), 1);
    AssetList_ClearArray(&self->file_entries, ADDR(EntryArray_Vtable), 0);
    AssetList_ClearArray(&self->age, ADDR(IntArray_Vtable), 0);
    AssetList_ClearArray(&self->priority, ADDR(IntArray_Vtable), 0);
    AssetList_ClearArray(&self->loaded, ADDR(OwnedArray_MusicVtable), 0);
}

/* releases a buffer the array owns and clears the pointer */
static void OwnedArray_Free(OwnedArray *array) {
    if (array->data != NULL && array->owns) {
        CALL(Mem_Free, array->data);
        array->owns = 0;
    }
    array->data = NULL;
}

/* frees the loaded, priority and age buffers when the list owns them */
GAME_FN(0x549780, THISCALL, void, AssetList_FreeArrays, (AssetList *self)) {
    OwnedArray_Free(&self->loaded);
    OwnedArray_Free(&self->priority);
    OwnedArray_Free(&self->age);
}

/* frees everything through the virtual destructor, then sets the count, allocates the loaded, priority
 * and age arrays and clears the loaded flags */
GAME_FN(0x5497e0, THISCALL, void, AssetList_SetCount, (uint32_t *self, int32_t count)) {
    CALL_THIS(((uint32_t *)*self)[0x48 / 4], self);
    CALL(AssetList_FreeArrays, self);
    self[1] = (uint32_t)count;
    if (count != 0) {
        CALL(ByteArray_Alloc, (uint8_t *)self + 0xc, count);
        CALL(AutoArray_Allocate, (uint8_t *)self + 0x18, count);
        CALL(AutoArray_Allocate, (uint8_t *)self + 0x24, count);
        CALL_THIS(((uint32_t *)*self)[0x44 / 4], self);
        for (int32_t i = 0; i < count; i++) {
            FIELD(uint8_t, FIELD(uint8_t *, self, 0x10), i) = 0;
        }
    }
}

/* sets a table of entries, ended by a null or empty name, and initializes the per-entry arrays */
GAME_FN(0x549840, THISCALL, uint32_t, AssetList_SetEntries, (AssetList *self, AssetEntry *list)) {
    if (self->can_refill == 0 && self->count != 0)
        return 0;
    self->entries = list;
    int32_t count = 0;
    for (AssetEntry *entry = list; entry->name != NULL && *entry->name != '\0'; entry++)
        count++;
    VCALL(self, ASSETLIST_SET_COUNT, count);
    for (int32_t i = 0; i < count; i++) {
        AssetEntry *entry = self->entries;
        ((uint32_t *)self->priority.data)[i] = entry->priority;
        ((uint32_t *)self->age.data)[i] = 0;
    }
    return 0;
}

/* Reads a list file, skipping blank lines and // comments, into two arrays: file_entries gets a name and a
 * priority per line, file_names the names as strings. The file's name is a String passed by value. */
GAME_FN(0x5498b0, THISCALL, uint32_t, AssetList_LoadFromFile,
        (AssetList *self, uint32_t name_alloc, char *name_text, uint32_t name_length, uint32_t name_room)) {
    struct {   /* the original's frame order: what a callee writes past one local lands in the next */
        OwnedArray array;   /* the array handed over to this, and the string Token_Read fills */
        int32_t value;
        char *cursor;
        GameFile reader;
        char line[0x100];
        char counted[0x100];
    } f;
    uint32_t count, offset, index, result, entries, text, block, names, token;

    if (!self->can_refill && self->count != 0) {
        CALL(String_Tidy, STACK_ARGS(String, 0), 1);
        return 0;
    }

    CALL(GameFile_Construct, &f.reader);
    result = CALL(GameFile_LoadInSearchPaths, &f.reader, STACK_ARGS(String, 0));
    if (result != 0)
        goto error;

    count = 0;
    for (;;) {
        result = CALL(GameFile_ReadLine, &f.reader, f.counted, 0x100);
        if (result == 1)
            break;
        if (result != 0)
            goto error;
        if (f.counted[0] == 0)
            continue;
        if (f.counted[0] == '/' && f.counted[1] == '/')
            continue;
        count++;
    }

    entries = CALL(Mem_Alloc, count * sizeof(AssetEntry) + 8);
    f.array.vtbl = ADDR(EntryArray_Vtable);
    f.array.data = (void *)entries;
    f.array.owns = 1;
    CALL(OwnedArray_MoveFrom, &self->file_entries, &f.array);
    f.array.vtbl = ADDR(EntryArray_Vtable);
    CALL(AutoArray_Free, &f.array);

    block = CALL(Mem_Alloc, count * sizeof(String) + 4);
    f.value = (int32_t)block;
    if (block != 0) {
        names = block + 4;
        *(uint32_t *)block = count;
        CALL(Array_ConstructEach, names, sizeof(String), count, AT_Vector_ConstructElement, AT_RefString_Tidy);
    } else {
        names = 0;
    }
    f.array.data = (void *)names;
    f.array.vtbl = ADDR(NameArray_Vtable);
    f.array.owns = 1;
    CALL(NameArray_Take, &self->file_names, &f.array);
    f.array.vtbl = ADDR(NameArray_Vtable);
    CALL(NameArray_Free, &f.array);

    CALL(GameFile_Rewind, &f.reader);
    index = 0;
    offset = 0;
    for (;;) {
        result = CALL(GameFile_ReadLine, &f.reader, f.line, 0x100);
        if (result == 1)
            break;
        if (f.line[0] == 0)
            continue;
        if (f.line[0] == '/' && f.line[1] == '/')
            continue;

        f.cursor = f.line;
        token = CALL(Token_Read, &f.array, &f.cursor);
        CALL(String_AssignSub, (uint32_t)self->file_names.data + offset, token, 0, String_NoPosition);
        CALL(String_Tidy, &f.array, 1);
        result = CALL(Parse_Int, &f.cursor, &f.value);
        if (result == 0)
            ((int32_t *)self->file_entries.data)[index * 2 + 1] = f.value;
        else
            ((int32_t *)self->file_entries.data)[index * 2 + 1] = 0;
        text = *(uint32_t *)((uint32_t)self->file_names.data + offset + offsetof(String, text));
        if (text == 0)
            text = ADDR(String_Empty);
        index++;
        offset += sizeof(String);
        *(char **)((uint8_t *)self->file_entries.data + index * sizeof(AssetEntry) - 8) = (char *)text;
    }

    *(uint32_t *)((uint8_t *)self->file_entries.data + index * sizeof(AssetEntry)) = 0;
    {
        void *lines = self->file_entries.data;
        VCALL(self, ASSETLIST_SET_ENTRIES, lines);
    }
    CALL(GameFile_Destruct, &f.reader);

    if (name_text != 0) {
        uint8_t users = *(uint8_t *)(name_text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name_text - 1);
        else
            *(uint8_t *)(name_text - 1) = users - 1;
    }
    return 0;

error:
    CALL(GameFile_Destruct, &f.reader);
    CALL(String_Tidy, STACK_ARGS(String, 0), 1);
    return 1;
}

/* Loads one slot if it isn't, and notes its priority. */
GAME_FN(0x549ba0, THISCALL, uint32_t, AssetList_Load, (AssetList *self, int32_t idx, int32_t val)) {
    if (val != -1) {
        ((int32_t *)self->priority.data)[idx] = val;
        ((int32_t *)self->age.data)[idx] = 0;
    }
    if (((uint8_t *)self->loaded.data)[idx] != 0) {
        return 0;
    }
    ((uint8_t *)self->loaded.data)[idx] = 1;
    return VCALL(self, ASSETLIST_LOAD_SLOT, idx);
}

/* clears an indexed flag and its entry, then notifies the object through vtable slot 0x3c */
GAME_FN(0x549be0, THISCALL, void, AssetList_Unload, (uint8_t *self, uint32_t index)) {
    uint8_t *flags = *(uint8_t **)(self + 0x10);

    if (flags[index] != 0) {
        flags[index] = 0;
        *(uint32_t *)(*(uint8_t **)(self + 0x28) + index * 4) = 0;
        CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x3c), self, index);
    }
}

/* Forwards to the unload-by-priority virtual with the whole range. */
GAME_FN(0x549c10, THISCALL, uint32_t, AssetList_UnloadAllByPriority, (AssetList *self, int32_t limit)) {
    return VCALL(self, ASSETLIST_UNLOAD_BY_PRIORITY, 0, self->count, limit);
}

/* Unloads slots in a range whose priority is at most the limit. */
GAME_FN(0x549c30, THISCALL, void, AssetList_UnloadByPriority, (AssetList *self, int32_t start, int32_t end, int32_t limit)) {
    for (int32_t i = start; i < end; i++) {
        if (((int32_t *)self->priority.data)[i] <= limit) {
            VCALL(self, ASSETLIST_UNLOAD, i);
        }
    }
}

/* Forwards to the unload-old virtual with the whole range. */
GAME_FN(0x549c70, THISCALL, uint32_t, AssetList_UnloadAllOld, (AssetList *self, int32_t arg)) {
    return VCALL(self, ASSETLIST_UNLOAD_OLD, 0, self->count, arg);
}

/* Unloads slots in a range whose age has reached the threshold. */
GAME_FN(0x549c90, THISCALL, void, AssetList_UnloadOld, (AssetList *self, int32_t start, int32_t end, int32_t threshold)) {
    for (int32_t i = start; i < end; i++) {
        if (((int32_t *)self->age.data)[i] >= threshold) {
            VCALL(self, ASSETLIST_UNLOAD, i);
        }
    }
}

/* Bumps the age of every slot. */
GAME_FN(0x549cd0, THISCALL, uint32_t, AssetList_Age, (AssetList *self)) {
    int32_t i;
    for (i = 0; i < self->count; i++) {
        ((int32_t *)self->age.data)[i] = ((int32_t *)self->age.data)[i] + 1;
    }
    return (uint32_t)i;
}
