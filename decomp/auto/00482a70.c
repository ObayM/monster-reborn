#include "../decomp.h"

/* decrements the reference count stored just before a refcounted buffer, freeing it at zero */
static void Ref_DecRef_482a70(uint32_t p) {
    volatile uint8_t *pc;
    uint8_t ch;
    if (p == 0) return;
    pc = (volatile uint8_t *)(p - 1);
    ch = *pc;
    if (ch == 0 || ch == 0xff) {
        CALL(Mem_Free, (uint32_t)pc);
    } else {
        *pc = (uint8_t)(ch - 1);
    }
}

GAME_FN(0x482a70, THISCALL, int32_t, Registry_QueryDword,
        (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9))
{
    uint32_t *str = STACK_ARGS(uint32_t, 0);
    uint32_t tmp[4];
    uint32_t size = 4;
    uint32_t type = 4;
    uint32_t hkey = (uint32_t)(uintptr_t)tmp;

    CALL(String_CopyConstruct, tmp, str);

    CALL(Registry_OpenKey, self, tmp[0], tmp[1], tmp[2], tmp[3], &hkey);

    uint32_t name = a6;

    int32_t status = (int32_t)WIN32(RegQueryValueExA,
                                       hkey, name ? name : ADDR(String_Empty), 0,
                                       &type, a9, &size);

    Ref_DecRef_482a70(a2);

    str[1] = str[2] = str[3] = 0;

    Ref_DecRef_482a70(name);

    return status;
}
