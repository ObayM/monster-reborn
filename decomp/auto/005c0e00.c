#include "../types/sound.h"

/* shutdown/cleanup of global resource block at Sfx_Bank..Sfx_Lengths; always returns 1 */
GAME_FN(0x5c0e00, CDECLCALL, uint32_t, Sfx_FreeAll, (void)) {
    void *entry;
    if (Sfx_Entries != 0) {
        int32_t count = 0;
        int32_t offset = 0;
        if ((int32_t)CALL(Sfx_GetCount) > 0) {
            do {
                entry = (void *)(offset + Sfx_Entries);
                CALL(Sfx_ClearTimers, &entry);
                count++;
                offset += 0x18;
            } while (count < (int32_t)CALL(Sfx_GetCount));
        }
    }
    if (Sfx_Lengths != 0) {
        CALL(Mem_Free, Sfx_Lengths);
        Sfx_Lengths = 0;
    }
    if (Sfx_Bank != 0) {
        SoundList *bank = (SoundList *)(uintptr_t)Sfx_Bank;
        VCALL(bank, SOUND_FADE_OUT, 0x7fffffff);
    }
    if (Sfx_LoadList != 0) {
        CALL(Mem_Free, Sfx_LoadList);
        Sfx_LoadList = 0;
    }
    if (Sfx_Bank != 0) {
        SoundList *bank = (SoundList *)(uintptr_t)Sfx_Bank;
        VCALL(bank, ASSETLIST_DELETE, 1);
        Sfx_Bank = 0;
    }
    if (Sfx_Entries != 0) {
        CALL(Mem_Free, Sfx_Entries);
        Sfx_Entries = 0;
    }
    if (Sfx_Paths != 0) {
        CALL(Mem_Free, Sfx_Paths);
        Sfx_Paths = 0;
    }
    return 1;
}
