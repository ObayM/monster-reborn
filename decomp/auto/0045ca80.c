#include "../decomp.h"

/* queries "system"/"flcrc" from the registry and falls back to timestamping and writing them back */
GAME_FN(0x45ca80, THISCALL, uint32_t, Registry_CheckConfig_45ca80, (uint8_t *self))
{
    uint8_t *g = (uint8_t *)guest_frame();
    uint32_t regObj = GAME_VAR(uint32_t, 0x5f33f8);
    uint8_t *tempA = g - 0x18;   /* stack temporary, "flcrc" */
    uint8_t *tempB = g - 0x28;   /* stack temporary, "system" */
    uint32_t *tA = (uint32_t *)(void *)tempA;
    uint32_t *tB = (uint32_t *)(void *)tempB;
    uint32_t res, iface, r;
    uint32_t *vtbl;

    guest_shift(-0x18);
    FIELD(uint32_t, g, 0x0c) = (uint32_t)(uintptr_t)tempA;
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)tempA, 0x5ebe9c,
              (uint32_t)(uintptr_t)(g + 0x08));
    guest_shift(-0x10);
    FIELD(uint32_t, g, 0x10) = (uint32_t)(uintptr_t)tempB;
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)tempB, 0x5eb720,
              (uint32_t)(uintptr_t)(g + 0x09));

    guest_shift(0x28);
    res = CALL_THIS(0x482980, regObj,
                    tB[0], tB[1], tB[2], tB[3],
                    tA[0], tA[1], tA[2], tA[3],
                    (uint32_t)(uintptr_t)(g + 0x1c), 0x0d);

    if (res == 0) {
        iface = GAME_VAR(uint32_t, 0x5f301c);
        vtbl = *(uint32_t **)(uintptr_t)iface;
        r = CALL_THIS(vtbl[1], iface, (uint32_t)(uintptr_t)(g + 0x1c), 8u,
                      (uint32_t)(uintptr_t)(self + 4));
        return (r != 0) ? 1u : 0u;
    }

    r = CALL_CDECL(0x5c40b7, 0);
    FIELD(uint32_t, g, 0x18) = r;
    FIELD(uint8_t, g, 0x14) = 1;
    FIELD(uint32_t, self, 8) = r;

    iface = GAME_VAR(uint32_t, 0x5f301c);
    vtbl = *(uint32_t **)(uintptr_t)iface;
    CALL_THIS(vtbl[0], iface, (uint32_t)(uintptr_t)(g + 0x14), 8u,
              (uint32_t)(uintptr_t)(g + 0x1c));

    guest_shift(-0x18);
    FIELD(uint32_t, g, 0x10) = (uint32_t)(uintptr_t)tempA;
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)tempA, 0x5ebe9c,
              (uint32_t)(uintptr_t)(g + 0x0a));
    guest_shift(-0x10);
    FIELD(uint32_t, g, 0x0c) = (uint32_t)(uintptr_t)tempB;
    CALL_THIS(0x40e960, (uint32_t)(uintptr_t)tempB, 0x5eb720,
              (uint32_t)(uintptr_t)(g + 0x0b));

    guest_shift(0x28);
    CALL_THIS(0x482650, regObj,
              tB[0], tB[1], tB[2], tB[3],
              tA[0], tA[1], tA[2], tA[3],
              (uint32_t)(uintptr_t)(g + 0x1c), 0x0d);

    return 0;
}
