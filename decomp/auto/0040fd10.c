#include "../decomp.h"

/* tears down the object and its member containers, then calls the base destructor */
GAME_FN(0x40fd10, THISCALL, uint32_t, sub_40fd10, (void *self)) {
    uint8_t *thisp = (uint8_t *)self;
    uint8_t *esi_sub;
    uint32_t arg;
    uint32_t out1 = 0;
    uint32_t out2 = 0;
    uint32_t out3 = 0;
    uint32_t count;
    uint32_t result1, result2;
    uint32_t uVar2;
    uint32_t local10;
    uint32_t base;
    uint32_t p, end;
    uint32_t ptr;
    uint8_t *edi68;
    uint8_t *esi2;
    uint32_t first, last;

    *(uint32_t *)(thisp + 0x00) = 0x5da594;
    esi_sub = thisp + 0xf4;
    *(uint32_t *)(thisp + 0xf4) = 0x5da604;
    arg = (uint32_t)(uintptr_t)esi_sub;

    result1 = CALL_THIS(0x413640, (void *)0x5f3328, &out1, &arg);
    result2 = CALL_THIS(0x413620, (void *)0x5f3328, &out2, &arg);
    uVar2 = *(uint32_t *)(uintptr_t)result2;
    local10 = *(uint32_t *)(uintptr_t)result1;

    count = 0;
    CALL_CDECL(0x413a30, uVar2, local10, &count, out2);
    CALL_THIS(0x412cd0, (void *)0x5f3328, &out3, uVar2, local10);

    if ((uint32_t)(uintptr_t)esi_sub != 0)
        base = (uint32_t)(uintptr_t)esi_sub + 4;
    else
        base = 0;

    end = *(uint32_t *)(uintptr_t)(base + 8);
    p = *(uint32_t *)(uintptr_t)(base + 4);
    while (p != end) {
        uint32_t vtbl = *(uint32_t *)(uintptr_t)p;
        uint32_t fn = *(uint32_t *)(uintptr_t)vtbl;
        CALL_THIS(fn, (void *)(uintptr_t)p, 0);
        p += 0x10;
    }

    CALL_CDECL(0x54a2d0, (void *)(uintptr_t)*(uint32_t *)(uintptr_t)(base + 4));
    *(uint32_t *)(uintptr_t)(base + 4) = 0;
    *(uint32_t *)(uintptr_t)(base + 8) = 0;
    *(uint32_t *)(uintptr_t)(base + 0xc) = 0;

    edi68 = thisp + 0x68;
    ptr = *(uint32_t *)(thisp + 0xe8);
    if (ptr != 0) {
        uint8_t b = *(uint8_t *)(uintptr_t)(ptr - 1);
        if (b == 0 || b == 0xff) {
            CALL_CDECL(0x54a2d0, (void *)(uintptr_t)(ptr - 1));
        } else {
            *(uint8_t *)(uintptr_t)(ptr - 1) = (uint8_t)(b - 1);
        }
    }
    *(uint32_t *)(thisp + 0xe8) = 0;
    *(uint32_t *)(thisp + 0xec) = 0;
    *(uint32_t *)(thisp + 0xf0) = 0;

    *(uint32_t *)(edi68) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (void *)edi68, 0x7fffffff);

    esi2 = edi68 + 0x5c;
    first = *(uint32_t *)(esi2 + 4);
    last = *(uint32_t *)(esi2 + 8);
    CALL_THIS(0x413950, (void *)esi2, first, last);

    first = *(uint32_t *)(esi2 + 4);
    last = *(uint32_t *)(esi2 + 8);
    CALL_THIS(0x413a00, (void *)esi2, first, last);

    CALL_CDECL(0x54a2d0, (void *)(uintptr_t)*(uint32_t *)(uintptr_t)(esi2 + 4));
    *(uint32_t *)(esi2 + 4) = 0;
    *(uint32_t *)(esi2 + 8) = 0;
    *(uint32_t *)(esi2 + 0xc) = 0;

    CALL_THIS(0x549630, (void *)edi68);
    return CALL_THIS(0x54b510, (void *)thisp);
}
