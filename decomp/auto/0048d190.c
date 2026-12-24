#include "../decomp.h"

/* Copies two dwords and a parameter into the global object, initializes its fields, and flags this+0x11. */
GAME_FN(0x48d190, THISCALL, uint32_t, sub_48d190, (uint8_t *self, uint32_t *param1, uint32_t param2)) {
    uint32_t b = *(uint32_t *)((uint8_t *)param1 + 4);
    uint32_t a;
    uint8_t *p;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    if (p == 0) {
        self[0x11] = 1;
        return (uint32_t)param1;
    }

    a = *(uint32_t *)param1;
    *(uint32_t *)(p + 0x14) = a;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    *(uint32_t *)(p + 0x18) = b;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    *(uint32_t *)(p + 0x1c) = param2;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    *(uint32_t *)(p + 0x20) = param2;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    if (p == 0) {
        self[0x11] = 1;
        return 0;
    }
    if (p[4] != 0) {
        self[0x11] = 1;
        return (uint32_t)p;
    }

    p[5] = 1;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    *(uint32_t *)(p + 8) = 4;

    p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    *(uint32_t *)(p + 0x10) = 0x20;

    self[0x11] = 1;
    return (uint32_t)p;
}
