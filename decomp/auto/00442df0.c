#include "../decomp.h"

/* Resets the six slot objects and spawns the staged effect object. */
GAME_FN(0x442df0, THISCALL, uint32_t, AttributeDialog_Draw, (uint8_t *self, uint8_t *argObj))
{
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *objA;
    uint8_t *vt;
    uint8_t *emb;
    uint8_t *arr1;
    uint8_t *arr2;
    uint8_t *objB;
    uint8_t *p;
    uint8_t *callArg;
    uint8_t *argVtP;
    uint8_t *embVt;
    uint8_t *res;
    uint32_t idx;
    uint32_t i;
    uint32_t step;
    uint32_t mask;
    uint32_t v0;
    uint32_t v1;
    uint32_t objD;
    int32_t dividend;
    int32_t divisor;
    int32_t v188;

    CALL(Dialog_Draw, self, argObj);
    if (FIELD(uint32_t, self, 0x14) != 0)
        return FIELD(uint32_t, self, 0x14);

    objA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x138);
    emb = self + 0xe8;
    FIELD(uint32_t, fr, 0x14) = 0;
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, objA, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), objA, fr + 0x14);

    idx = FIELD(uint32_t, fr, 0x14);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, emb, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), emb, idx, 0xffffffffu);

    arr1 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x110);
    idx = FIELD(uint32_t, fr, 0x14);
    FIELD(uint32_t, arr1, idx * 4u) = 0;

    arr2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x148);
    idx = FIELD(uint32_t, fr, 0x14);
    objB = (uint8_t *)(uintptr_t)FIELD(uint32_t, arr2, idx * 8u + 4u);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, objB, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x38), objB, fr + 0x10, fr + 0x1c);

    dividend = FIELD(int32_t, fr, 0x10);
    p = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xf0);
    divisor = FIELD(int32_t, p, 4);
    step = (uint32_t)(dividend / divisor);
    FIELD(uint32_t, fr, 0x10) = step;

    for (i = 0; i < 6u; i++) {
        res = (uint8_t *)(uintptr_t)CALL(AttributeDialog_GetSlotPos, self, fr + 0x30, i);

        v0 = FIELD(uint32_t, res, 0);
        v1 = FIELD(uint32_t, res, 4);
        FIELD(uint32_t, fr, 0x20) = v0;
        FIELD(uint32_t, fr, 0x24) = v1;
        step = FIELD(uint32_t, fr, 0x10);
        FIELD(uint32_t, fr, 0x38) = i * step;
        FIELD(uint32_t, fr, 0x44) = FIELD(uint32_t, fr, 0x1c);
        FIELD(uint32_t, fr, 0x28) = step + step;
        v0 = FIELD(uint32_t, fr, 0x1c);
        FIELD(uint32_t, fr, 0x2c) = v0 + v0;
        FIELD(uint32_t, fr, 0x3c) = 0;
        FIELD(uint32_t, fr, 0x40) = (i + 1u) * step;
        FIELD(uint32_t, fr, 0x18) = 0x100u;

        mask = 1u << (i & 31u);
        if (((FIELD(uint32_t, self, 0x10) & mask) == 0) ||
            ((FIELD(uint8_t, self, 0x190) & 2u) != 0)) {
            if ((FIELD(uint32_t, self, 0x19c) & mask) == 0) {
                FIELD(uint32_t, fr, 0x18) = 0x20u;
            } else if (i != FIELD(uint32_t, self, 0x188)) {
                FIELD(uint32_t, fr, 0x18) = 0x80u;
            }
        }

        objA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x138);
        FIELD(uint32_t, fr, 0x14) = 0;
        vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, objA, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), objA, fr + 0x14);

        idx = FIELD(uint32_t, fr, 0x14);
        vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, emb, 0);
        CALL_THIS(FIELD(uint32_t, vt, 8), emb, idx, 0xffffffffu);

        arr1 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x110);
        idx = FIELD(uint32_t, fr, 0x14);
        FIELD(uint32_t, arr1, idx * 4u) = 0;

        arr2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x148);
        idx = FIELD(uint32_t, fr, 0x14);
        objB = (uint8_t *)(uintptr_t)FIELD(uint32_t, arr2, idx * 8u + 4u);
        callArg = (uint8_t *)(uintptr_t)FIELD(uint32_t, fr, 0x4c);
        vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, callArg, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x48), callArg,
                  objB,
                  FIELD(uint32_t, fr, 0x20),
                  FIELD(uint32_t, fr, 0x24),
                  FIELD(uint32_t, fr, 0x18),
                  fr + 0x38,
                  fr + 0x28,
                  0);
    }

    v188 = FIELD(int32_t, self, 0x188);
    if (v188 < 0)
        return (uint32_t)v188;

    emb = self + 0x174;
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, emb, 0);
    objB = (uint8_t *)(uintptr_t)CALL_THIS(FIELD(uint32_t, vt, 8), emb);

    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, objB, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x38), objB, fr + 0x10, fr + 0x1c);

    dividend = FIELD(int32_t, fr, 0x10);
    v0 = FIELD(uint32_t, self, 0x20) + 0x18u;
    v1 = FIELD(uint32_t, self, 0x1c) - (uint32_t)(dividend / 2);

    callArg = (uint8_t *)(uintptr_t)FIELD(uint32_t, fr, 0x4c);
    argVtP = (uint8_t *)(uintptr_t)FIELD(uint32_t, callArg, 0);
    embVt = (uint8_t *)(uintptr_t)FIELD(uint32_t, emb, 0);
    objD = CALL_THIS(FIELD(uint32_t, embVt, 8), emb);
    return CALL_THIS(FIELD(uint32_t, argVtP, 0x4c), callArg, objD, v1, v0, 0, 0, 0);
}
