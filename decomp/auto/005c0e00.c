#include "../decomp.h"

/* shutdown/cleanup of global resource block at Sfx_Bank..Sfx_Lengths; always returns 1 */
GAME_FN(0x5c0e00, CDECLCALL, uint32_t, Sfx_FreeAll, (void)) {
    void *local_4;
    if (Sfx_Entries != 0) {
        int32_t i = 0;
        int32_t off = 0;
        if ((int32_t)CALL(Sfx_GetCount) > 0) {
            do {
                local_4 = (void *)(off + Sfx_Entries);
                CALL(Sfx_ClearTimers, &local_4);
                i++;
                off += 0x18;
            } while (i < (int32_t)CALL(Sfx_GetCount));
        }
    }
    if (Sfx_Lengths != 0) {
        CALL(Mem_Free, Sfx_Lengths);
        Sfx_Lengths = 0;
    }
    if (GAME_VAR(uint32_t *, ADDR(Sfx_Bank)) != NULL) {
        uint32_t *obj = GAME_VAR(uint32_t *, ADDR(Sfx_Bank));
        CALL_THIS(((uint32_t *)*obj)[5], obj, 0x7fffffff);
    }
    if (Sfx_LoadList != 0) {
        CALL(Mem_Free, Sfx_LoadList);
        Sfx_LoadList = 0;
    }
    if (GAME_VAR(uint32_t *, ADDR(Sfx_Bank)) != NULL) {
        uint32_t *obj = GAME_VAR(uint32_t *, ADDR(Sfx_Bank));
        CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
        GAME_VAR(uint32_t *, ADDR(Sfx_Bank)) = NULL;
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
