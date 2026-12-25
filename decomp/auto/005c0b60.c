#include "../decomp.h"

/* Builds the sound-effect table: counts the name list at Sfx_Table, allocates and fills the
 * per-sound arrays, and frees everything again (returning 0) when any step fails */
GAME_FN(0x5c0b60, CDECLCALL, uint32_t, Sfx_LoadAll, (void)) {
    int32_t count = 0;
    int32_t i;
    uint32_t bank;
    uint32_t load_list;
    uint32_t paths;
    uint32_t entries;
    uint32_t lengths;
    uint32_t *out;
    uint32_t *list;

    if (Sfx_Table[0] != 0) {
        uint32_t name_addr = ADDR(Sfx_Table);
        uint32_t next_name;
        do {
            next_name = *(uint32_t *)(name_addr + 0x10);
            name_addr += 0x10;
            count++;
        } while (next_name != 0);
    }
    Sfx_Count = count;
    if (count == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    bank = CALL(Mem_Alloc, 0x6c);
    if (bank != 0) {
        bank = CALL(SoundList_Construct, bank);
    }
    Sfx_Bank = bank;
    if (bank == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    load_list = CALL(Mem_Alloc, (uint32_t)(count * 8 + 8));
    Sfx_LoadList = load_list;
    out = (uint32_t *)load_list;
    if (load_list == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    paths = CALL(Mem_Alloc, (uint32_t)count << 8);
    Sfx_Paths = paths;
    if (paths == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t path = (uint32_t)i * 0x100 + Sfx_Paths;
            uint32_t folder = Sfx_Folder;
            uint32_t name = *(uint32_t *)(ADDR(Sfx_Table) + (uint32_t)i * 0x10);
            WIN32_CDECL(wsprintfA, path, STR(0x5f0a0c, "%s%s"), folder, name);
            out[1] = 0x10;
            out[0] = (uint32_t)i * 0x100 + Sfx_Paths;
            out += 2;
            i++;
        } while (i < count);
    }
    out[0] = 0;

    /* SoundList_SetEntries (vtable slot ASSETLIST_SET_ENTRIES) */
    list = (uint32_t *)Sfx_Bank;
    CALL_THIS(((uint32_t *)*list)[1], list, Sfx_LoadList);

    entries = CALL(Mem_Alloc, (uint32_t)(count * 0x18));
    Sfx_Entries = entries;
    if (entries == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t *entry;
            void *timers;
            list = (uint32_t *)Sfx_Bank;
            if (CALL_THIS(((uint32_t *)*list)[2], list, (uint32_t)i, 0xffffffffu) != 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            entry = (uint32_t *)(Sfx_Entries + (uint32_t)i * 0x18);
            entry[0] = 0x57331001;
            entry[1] = CALL(SoundList_Get, Sfx_Bank, (uint32_t)i);
            timers = entry;
            entry[2] = *(uint32_t *)(ADDR(Sfx_Table) + (uint32_t)i * 0x10 + 8);
            CALL(Sfx_ClearTimers, &timers);
            i++;
        } while (i < count);
    }

    lengths = CALL(Mem_Alloc, (uint32_t)count * 4);
    Sfx_Lengths = lengths;
    if (lengths == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t ok = CALL(Sfx_ReadLength, &i);
            if ((ok & 0xff) == 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            i++;
        } while (i < count);
    }
    return 1;
}
