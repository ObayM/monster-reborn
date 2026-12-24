#include "../decomp.h"

/* constructs two sub-objects, installs vtables and initialises both elements' fields */
GAME_FN(0x4404e0, THISCALL, uint8_t *, sub_4404e0, (uint8_t *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t i;
    int32_t n;
    uint32_t a2;

    CALL_THIS(0x43ff80, self);
    CALL_THIS(0x486050, self + 0x34, (uint8_t *)guest_frame() + 0x13);
    CALL_THIS(0x43f880, self + 0x48);
    CALL_THIS(0x41ae80, self + 0x5c);

    *(uint32_t *)self = 0x5dad30;
    CALL_THIS(0x487e70, self, param_2, 0);

    CALL_STD(0x5c3e67, (uint32_t)(self + 0xe8), 0xb8, 2, 0x440690, 0x4188f0);

    n = *(int32_t *)(self + 0x2c);
    *(uint32_t *)self = 0x5dade0;
    if (n <= 200) n = 200;
    a2 = *(uint32_t *)(self + 0x30) + 100;
    CALL_THIS(0x488140, self, (uint32_t)n, a2);

    for (i = 0; i < 2; i++) {
        uint8_t *esi = self + 0xe8 + 0xb8 * i;
        uint32_t vtbl = *(uint32_t *)esi;
        uint32_t b;
        uint16_t w;
        uint16_t *wslot;
        uint32_t c;
        uint32_t v;

        CALL_THIS(*(uint32_t *)(vtbl + 0x10), esi, param_3);

        b = (i == 0) ? 1u : (param_4 & 1u);
        w = (uint16_t)(((((b & 1u) << 1) | (i & 1u)) << 14) |
                       (GAME_VAR(uint8_t, 0xa54e5c) & 1u) | 0x3eu);

        wslot = (uint16_t *)((uint8_t *)guest_frame() + 0x28);
        *wslot = w;
        CALL_THIS(0x4189d0, esi, wslot);
        CALL_THIS(0x418a80, esi);

        c = (uint32_t)(*(int32_t *)(self + 0x30) / 2) +
            *(uint32_t *)(self + 0x20) - 50u;
        *(uint32_t *)(esi + 0x3c) = c;
        *(uint8_t *)(esi + 0x22) = 1;
        v = *(uint32_t *)(self + 0x1c) + i * 100u - 50u;
        *(uint32_t *)(esi + 0x38) = v;
        *(uint32_t *)(esi + 0x30) = v;
        *(uint32_t *)(esi + 0x28) = v;
        *(uint32_t *)(esi + 0x2c) = c;
        *(uint32_t *)(esi + 0x34) = c;
        *(uint32_t *)(esi + 0x0c) = 0x701;
        *(uint8_t *)(esi + 0x04) = 0;
    }

    return self;
}
