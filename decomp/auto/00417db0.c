#include "../decomp.h"

/* initializes the global render/UI object if needed, shows it on arg's target, and clears a flag when a threshold is reached */
GAME_FN(0x417db0, THISCALL, void, sub_417db0, (uint8_t *self, uint8_t *arg)) {
    uint8_t *base = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f2fb8);

    if (FIELD(uint32_t, base, 0x3b4) == 0) {
        uint32_t v = CALL_CDECL(0x54d760);
        uint32_t vtbl = FIELD(uint32_t, base, 0x3b0);
        uint32_t objaddr = (uint32_t)(uintptr_t)(base + 0x3b0);
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), objaddr);
        if (v != 0) {
            FIELD(uint32_t, base, 0x3b4) = v;
            FIELD(uint32_t, base, 0x3bc) = objaddr;
            FIELD(uint32_t, base, 0x3b8) = objaddr;
        }
        uint32_t obj = FIELD(uint32_t, base, 0x3b4);
        uint32_t objvtbl = *(uint32_t *)(uintptr_t)obj;
        CALL_THIS(*(uint32_t *)(uintptr_t)(objvtbl + 0x68), obj, 800u, 600u, 0u);
        obj = FIELD(uint32_t, base, 0x3b4);
        FIELD(uint8_t, (void *)(uintptr_t)obj, 0x7a) = 1;
    }

    uint32_t argvtbl = *(uint32_t *)(uintptr_t)arg;
    uint32_t state = FIELD(uint32_t, base, 0x3b4);
    CALL_THIS(*(uint32_t *)(uintptr_t)(argvtbl + 0xc), arg, state, 0u, 0u, 0u, 0u, 0u);

    if ((int32_t)FIELD(uint32_t, self, 0x10) >= 0x300) {
        FIELD(uint8_t, self, 4) = 0;
        uint32_t p = GAME_VAR(uint32_t, 0x5f3400);
        if (p != 0) {
            FIELD(uint8_t, (void *)(uintptr_t)p, 5) = 0;
        }
    }
}
