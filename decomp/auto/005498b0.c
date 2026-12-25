#include "../types/game_file.h"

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
