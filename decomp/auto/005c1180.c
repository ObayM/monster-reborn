#include "../decomp.h"

/* Initialises the sound-file table: builds full paths from a base dir and the name list at Music_Table */
GAME_FN(0x5c1180, CDECLCALL, uint8_t, Music_Init, (uint32_t baseDir)) {
    if (Music_IsReady != 0) {
        return 0;
    }
    CALL(Mem_Fill32, 0xa538a0, 0, 9);
    Music_Tag = 0x57331002;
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
        int32_t n = 0;
        uint32_t p = ADDR(Music_Table);
        uint32_t next;
        do {
            next = *(uint32_t *)(p + 0x10);
            p += 0x10;
            n++;
        } while (next != 0);
        Music_Count = n;
        if (n == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
        Music_Paths = CALL(Mem_Alloc, (uint32_t)n << 8);
        if (Music_Paths == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
    }
    {
        int32_t i = 0;
        uint32_t off = 0;
        uint32_t src = ADDR(Music_Table);
        while (i < Music_Count) {
            WIN32_CDECL(wsprintfA, Music_Paths + off,
                       STR(0x5f0a0c, "%s%s"), Music_Folder, *(uint32_t *)src);
            i++;
            src += 0x10;
            off += 0x100;
        }
    }
    Music_Volume = 0x7f;
    Music_AudibleVolume = 0x7f;
    Music_IsReady = 1;
    return 1;
}
