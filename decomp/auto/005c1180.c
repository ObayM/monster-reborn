#include "../types/audio.h"

/* Initialises the sound-file table: builds full paths from a base dir and the name list at Music_Table */
GAME_FN(0x5c1180, CDECLCALL, uint8_t, Music_Init, (uint32_t baseDir)) {
    if (Music_IsReady != 0) {
        return 0;
    }
    CALL(Mem_Fill32, &Music_Count, 0, 9);
    Music_Tag = MUSIC_TAG;
    CALL(Audio_DeleteMusic);
    if (baseDir == 0) {
        CALL(Music_Shutdown);
        return 0;
    }
    Music_Folder = baseDir;
    Music_Count = 0;
    if (GAME_VAR(uint32_t, ADDR(Music_Table)) == 0) {
        CALL(Music_Shutdown);
        return 0;
    }
    {
        int32_t count = 0;
        uint32_t entry = ADDR(Music_Table);
        uint32_t next;
        do {
            next = *(uint32_t *)(entry + 0x10);
            entry += 0x10;
            count++;
        } while (next != 0);
        Music_Count = count;
        if (count == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
        Music_Paths = CALL(Mem_Alloc, (uint32_t)count << 8);
        if (Music_Paths == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
    }
    {
        int32_t index = 0;
        uint32_t pathOffset = 0;
        uint32_t name = ADDR(Music_Table);
        while (index < Music_Count) {
            WIN32_CDECL(wsprintfA, Music_Paths + pathOffset,
                       STR(0x5f0a0c, "%s%s"), Music_Folder, *(uint32_t *)name);
            index++;
            name += 0x10;
            pathOffset += 0x100;
        }
    }
    Music_Volume = 127;
    Music_AudibleVolume = 127;
    Music_IsReady = 1;
    return 1;
}
