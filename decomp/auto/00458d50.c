#include "../decomp.h"

/* initializes a global interface object once, then forwards to a virtual method on the argument */
GAME_FN(0x458d50, STDCALL, uint32_t, sub_458d50, (uint8_t *param)) {
    uint8_t *base = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f2fb8);
    uint8_t *edi = base + 0x38c;

    if (FIELD(uint32_t, edi, 0x28) == 0) {
        uint32_t obj = CALL_CDECL(0x54d760);
        uint8_t *esi = edi + 0x24;
        CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 4), esi);
        if (obj != 0) {
            FIELD(uint32_t, esi, 0x4) = obj;
            FIELD(uint32_t, esi, 0xc) = (uint32_t)(uintptr_t)esi;
            FIELD(uint32_t, esi, 0x8) = (uint32_t)(uintptr_t)esi;
        }
        uint32_t v = FIELD(uint32_t, edi, 0x28);
        uint32_t vtbl = *(uint32_t *)(uintptr_t)v;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x68), v, 0x320, 0x258, 0);
        v = FIELD(uint32_t, edi, 0x28);
        ((uint8_t *)(uintptr_t)v)[0x7a] = 1;
    }
    uint32_t obj = FIELD(uint32_t, edi, 0x28);
    uint32_t vtbl = *(uint32_t *)param;
    return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0xc), param, obj, 0, 0, 0, 0, 0);
}
