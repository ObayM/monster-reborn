#include "../decomp.h"

/* initializes the ending screen: loads ending/ending.txt into the panel and resets its state */
GAME_FN(0x458e40, THISCALL, uint32_t, Ending_Init, (uint8_t *self)) {
    uint8_t *slotp = (uint8_t *)guest_frame() + 0x8;
    uint32_t base;
    uint8_t *edi;
    uint32_t obj, vtbl, idx, ret;

    base = *(uint32_t *)(self + 0xc);
    *(uint32_t *)(self + 0x9c) = (uint32_t)(uintptr_t)self;
    CALL(KeyBindings_IgnoreUntilUpdate, (uint8_t *)(uintptr_t)(base + 0x410));

    base = *(uint32_t *)(self + 0xc);
    obj = base + 0x248;
    vtbl = *(uint32_t *)(uintptr_t)obj;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x18), (uint8_t *)(uintptr_t)obj);

    edi = self + 0x10;
    CALL(ImageList_LoadGameFile, edi, STR(0x5ebe44, "ending/ending.txt"));

    obj = *(uint32_t *)(edi + 0x50);
    vtbl = *(uint32_t *)(uintptr_t)obj;
    *(volatile uint32_t *)slotp = 1;
    CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (uint8_t *)(uintptr_t)obj, (uint32_t)(uintptr_t)slotp);
    idx = *(volatile uint32_t *)slotp;

    vtbl = *(uint32_t *)edi;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 8), edi, idx, 0xffffffff);

    *(uint32_t *)(uintptr_t)(*(uint32_t *)(edi + 0x28) + idx * 4) = 0;

    obj = *(uint32_t *)(edi + 0x60);
    obj = *(uint32_t *)(uintptr_t)(obj + idx * 8 + 4);
    vtbl = *(uint32_t *)(uintptr_t)obj;
    ret = CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x60), (uint8_t *)(uintptr_t)obj, 0xff, 0xff, 0xff);

    *(uint32_t *)(self + 0xa0) = 0;
    return ret;
}
