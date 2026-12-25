#include "../decomp.h"

/* builds the sound-effect table: counts the name list at Sfx_Table and allocates and fills the per-sound arrays; cleans up and returns 0 on failure */
GAME_FN(0x5c0b60, CDECLCALL, uint32_t, Sfx_LoadAll, (void)) {
    int32_t n = 0;
    int32_t i;
    uint32_t p;
    uint32_t *edi;
    uint32_t *obj;

    if (GAME_VAR(uint32_t, ADDR(Sfx_Table)) != 0) {
        uint32_t a = ADDR(Sfx_Table);
        uint32_t c;
        do {
            c = *(uint32_t *)(a + 0x10);
            a += 0x10;
            n++;
        } while (c != 0);
    }
    Sfx_Count = n;
    if (n == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    p = CALL(Mem_Alloc, 0x6c);
    if (p != 0) {
        p = CALL(SoundList_Construct, p);
    }
    Sfx_Bank = p;
    if (p == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    p = CALL(Mem_Alloc, (uint32_t)(n * 8 + 8));
    Sfx_LoadList = p;
    edi = (uint32_t *)p;
    if (p == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    p = CALL(Mem_Alloc, (uint32_t)n << 8);
    Sfx_Paths = p;
    if (p == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t buf = (uint32_t)i * 0x100 + Sfx_Paths;
            uint32_t pre = Sfx_Folder;
            uint32_t nm = *(uint32_t *)(ADDR(Sfx_Table) + (uint32_t)i * 0x10);
            WIN32_CDECL(wsprintfA, buf, STR(0x5f0a0c, "%s%s"), pre, nm);
            edi[1] = 0x10;
            edi[0] = (uint32_t)i * 0x100 + Sfx_Paths;
            edi += 2;
            i++;
        } while (i < n);
    }
    edi[0] = 0;

    obj = (uint32_t *)Sfx_Bank;
    CALL_THIS(((uint32_t *)*obj)[1], obj, Sfx_LoadList);

    p = CALL(Mem_Alloc, (uint32_t)(n * 0x18));
    Sfx_Entries = p;
    if (p == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t *e;
            void *loc;
            obj = (uint32_t *)Sfx_Bank;
            if (CALL_THIS(((uint32_t *)*obj)[2], obj, (uint32_t)i, 0xffffffffu) != 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            e = (uint32_t *)(Sfx_Entries + (uint32_t)i * 0x18);
            e[0] = 0x57331001;
            e[1] = CALL(SoundList_Get, Sfx_Bank, (uint32_t)i);
            loc = e;
            e[2] = *(uint32_t *)(0x5efd50 + (uint32_t)i * 0x10);
            CALL(Sfx_ClearTimers, &loc);
            i++;
        } while (i < n);
    }

    p = CALL(Mem_Alloc, (uint32_t)n * 4);
    Sfx_Lengths = p;
    if (p == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t r = CALL(Sfx_ReadLength, &i);
            if ((r & 0xff) == 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            i++;
        } while (i < n);
    }
    return 1;
}
