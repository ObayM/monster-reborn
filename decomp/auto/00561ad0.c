#include "../decomp.h"

/* Renders and composites scene layers into target surfaces, then restores renderer state. */
GAME_FN(0x561ad0, THISCALL, uint32_t, RenderSurface_561ad0, (uint8_t *self)) {
    uint32_t holderStore[3];
    uint8_t *holder = (uint8_t *)holderStore;
    uint8_t *renderer = self + 0x0c;

    int32_t clipW, clipH;
    int32_t surfW, surfH;

    CALL_THIS(0x545350, renderer, &clipW, &clipH);
    if (clipW == 0 || clipH == 0) {
        clipW = 1;
        clipH = 1;
    }

    uint32_t res = CALL_THIS(0x4975d0, FIELD(uint32_t, self, 0x08));
    uint32_t vtbl = FIELD(uint32_t, self, 0x00);

    if ((res & 0xffu) == 0) {
        if (CALL_THIS(FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl, 0x68),
                      self, (uint32_t)clipW, (uint32_t)clipH, 0u) != 0) {
            return 1;
        }
    } else {
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl, 0x38),
                  self, &clipW, &clipH);
    }

    uint32_t saved24 = FIELD(uint32_t, self, 0x24);
    uint32_t saved28 = FIELD(uint32_t, self, 0x28);

    CALL_THIS(0x544b40, renderer, 0xffffffffu);
    CALL_THIS(0x544b30, renderer, 0x00ffffffu);

    uint32_t saved20 = FIELD(uint32_t, self, 0x20);
    CALL_THIS(0x544ac0, renderer, 4u);

    uint32_t saved30 = FIELD(uint32_t, self, 0x30);
    uint32_t saved44 = FIELD(uint32_t, self, 0x44);

    CALL_THIS(0x544b20, renderer, saved30 * 4u);
    CALL_THIS(0x544b60, renderer, saved44 * 4u);

    CALL_THIS(0x496760, holder);
    uint32_t surfaceObj = FIELD(uint32_t, holder, 0x08);
    CALL_THIS(0x496c80, surfaceObj, 1u);

    CALL_THIS(0x545350, renderer, &surfW, &surfH);
    if (surfW == 0 || surfH == 0) {
        surfW = 1;
        surfH = 1;
    }

    if (CALL_THIS(0x496a80, surfaceObj, (uint32_t)surfW, (uint32_t)surfH) != 0) {
        CALL_THIS(0x4969f0, holder);
        return 2;
    }

    uint32_t data = CALL_THIS(0x496c90, surfaceObj);
    CALL_THIS(0x545200, renderer, data,
              FIELD(uint32_t, self, 0x58) * 4u,
              FIELD(uint32_t, self, 0x5c) * 4u);

    surfW >>= 2;
    surfH >>= 2;
    if (surfW < clipW) {
        clipW = surfW;
    }
    if (surfH < clipH) {
        clipH = surfH;
    }

    uint32_t colorConst =
        ((saved24 >> 16) & 0xffu) +
        ((saved24 & 0xffu) << 16) +
        (saved24 & 0xff00u);

    if (clipH > 0) {
        int32_t row;
        for (row = 0; row < clipH; row++) {
            uint32_t objDest = FIELD(uint32_t, self, 0x08);
            uint32_t metaD = CALL_THIS(0x496c00, objDest);
            uint32_t baseD = CALL_THIS(0x497810, objDest);
            uint32_t strideD = FIELD(uint32_t, (uint8_t *)(uint32_t)metaD, 0x08);
            uint32_t dstAddr = baseD + (strideD * (uint32_t)row) * 4u;

            uint32_t metaS = CALL_THIS(0x496c00, surfaceObj);
            uint32_t baseS = CALL_THIS(0x497810, surfaceObj);
            uint32_t strideS = FIELD(uint32_t, (uint8_t *)(uint32_t)metaS, 0x08);
            uint32_t p0 = baseS + ((strideS * (uint32_t)row) << 4);

            uint32_t meta1 = CALL_THIS(0x496c00, surfaceObj);
            uint32_t p1 = p0 + FIELD(uint32_t, (uint8_t *)(uint32_t)meta1, 0x08) * 4u;

            uint32_t meta2 = CALL_THIS(0x496c00, surfaceObj);
            uint32_t p2 = p1 + FIELD(uint32_t, (uint8_t *)(uint32_t)meta2, 0x08) * 4u;

            uint32_t meta3 = CALL_THIS(0x496c00, surfaceObj);
            uint32_t p3 = p2 + FIELD(uint32_t, (uint8_t *)(uint32_t)meta3, 0x08) * 4u;

            int32_t x;
            for (x = 0; x < clipW; x++) {
                uint32_t sum =
                    ((*(uint32_t *)(p3 + 0x0cu)) & 0xffu) +
                    ((*(uint32_t *)(p3 + 0x08u)) & 0xffu) +
                    ((*(uint32_t *)(p3 + 0x04u)) & 0xffu) +
                    ((*(uint32_t *)(p3 + 0x00u)) & 0xffu) +
                    ((*(uint32_t *)(p2 + 0x0cu)) & 0xffu) +
                    ((*(uint32_t *)(p2 + 0x08u)) & 0xffu) +
                    ((*(uint32_t *)(p2 + 0x04u)) & 0xffu) +
                    ((*(uint32_t *)(p2 + 0x00u)) & 0xffu) +
                    ((*(uint32_t *)(p1 + 0x0cu)) & 0xffu) +
                    ((*(uint32_t *)(p1 + 0x08u)) & 0xffu) +
                    ((*(uint32_t *)(p1 + 0x04u)) & 0xffu) +
                    ((*(uint32_t *)(p1 + 0x00u)) & 0xffu) +
                    ((*(uint32_t *)(p0 + 0x0cu)) & 0xffu) +
                    ((*(uint32_t *)(p0 + 0x08u)) & 0xffu) +
                    ((*(uint32_t *)(p0 + 0x04u)) & 0xffu) +
                    ((*(uint32_t *)(p0 + 0x00u)) & 0xffu);

                *(uint32_t *)dstAddr = ((sum & 0xff0u) << 20) + colorConst;

                dstAddr += 4u;
                p0 += 16u;
                p1 += 16u;
                p2 += 16u;
                p3 += 16u;
            }
        }
    }

    CALL_THIS(0x544b20, renderer, saved30);
    CALL_THIS(0x544b60, renderer, saved44);

    if (saved28 != 0xffffffffu) {
        uint32_t objStore[0x19];
        uint8_t *obj = (uint8_t *)objStore;

        CALL_THIS(0x560e50, obj);

        uint32_t n1 = GAME_VAR(uint32_t, 0x5da354);
        CALL_THIS(0x403f40, obj + 0x10, (uint32_t)(self + 0x10), 0u, n1);

        FIELD(uint32_t, obj, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, obj, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, obj, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, obj, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, obj, 0x30) = FIELD(uint32_t, self, 0x30);

        uint32_t n2 = GAME_VAR(uint32_t, 0x5da354);
        CALL_THIS(0x403f40, obj + 0x34, (uint32_t)(self + 0x34), 0u, n2);

        FIELD(uint32_t, obj, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, obj, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t, obj, 0x4d) = FIELD(uint8_t, self, 0x4d);
        FIELD(uint8_t, obj, 0x4c) = FIELD(uint8_t, self, 0x4c);
        FIELD(uint32_t, obj, 0x54) = FIELD(uint32_t, self, 0x54);
        FIELD(uint8_t, obj, 0x4e) = FIELD(uint8_t, self, 0x4e);
        FIELD(uint32_t, obj, 0x50) = FIELD(uint32_t, self, 0x50);

        CALL_THIS(0x544b30, obj + 0x0c, saved28);
        CALL_THIS(0x544b40, obj + 0x0c, 0xffffffffu);

        FIELD(uint32_t, obj, 0x58) = FIELD(uint32_t, obj, 0x50);
        FIELD(uint32_t, obj, 0x5c) = FIELD(uint32_t, obj, 0x54);

        CALL_THIS(0x5613c0, obj);

        if (clipH > 0) {
            int32_t row;
            for (row = 0; row < clipH; row++) {
                uint32_t objD = FIELD(uint32_t, self, 0x08);
                uint32_t metaD = CALL_THIS(0x496c00, objD);
                uint32_t baseD = CALL_THIS(0x497810, objD);
                uint32_t strideD = FIELD(uint32_t, (uint8_t *)(uint32_t)metaD, 0x08);
                uint32_t pAddr = baseD + (strideD * (uint32_t)row) * 4u;

                uint32_t objS = FIELD(uint32_t, obj, 0x08);
                uint32_t metaS = CALL_THIS(0x496c00, objS);
                uint32_t baseS = CALL_THIS(0x497810, objS);
                uint32_t strideS = FIELD(uint32_t, (uint8_t *)(uint32_t)metaS, 0x08);
                uint32_t qAddr = baseS + (strideS * (uint32_t)row) * 4u;

                int32_t x;
                for (x = 0; x < clipW; x++) {
                    uint32_t C2 = *(uint32_t *)qAddr;
                    uint32_t C1 = *(uint32_t *)pAddr;

                    uint32_t A1 = C1 >> 24;
                    uint32_t A2 = C2 >> 24;
                    uint32_t atten = (A2 * (255u - A1)) / 255u;
                    uint32_t total = A1 + atten;

                    if (total != 0) {
                        if (atten == 0) {
                            *(uint32_t *)qAddr = C1;
                        } else {
                            uint32_t r =
                                (((C1 & 0xff0000u) * A1) +
                                 ((C2 & 0xff0000u) * atten)) / total;
                            uint32_t g =
                                (((C1 & 0xff00u) * A1) +
                                 ((C2 & 0xff00u) * atten)) / total;
                            uint32_t b =
                                (((C1 & 0xffu) * A1) +
                                 ((C2 & 0xffu) * atten)) / total;
                            *(uint32_t *)pAddr =
                                (r & 0xff0000u) + (g & 0xff00u) + b + (total << 24);
                        }
                    }

                    pAddr += 4u;
                    qAddr += 4u;
                }
            }
        }

        FIELD(uint32_t, obj, 0x00) = 0x005db48c;
        CALL_THIS(0x544a40, obj + 0x0c);
        CALL_THIS(0x4969f0, obj);
    }

    CALL_THIS(0x544ac0, renderer, saved20);
    CALL_THIS(0x544b30, renderer, saved24);
    CALL_THIS(0x544b40, renderer, saved28);

    uint32_t finalObj = FIELD(uint32_t, self, 0x08);
    uint32_t finalVtbl = FIELD(uint32_t, (uint8_t *)(uint32_t)finalObj, 0x00);
    uint32_t flagPtr = CALL_THIS(
        FIELD(uint32_t, (uint8_t *)(uint32_t)finalVtbl, 0x90), finalObj);
    *(uint8_t *)(uint32_t)flagPtr = 1;

    CALL_THIS(0x4969f0, holder);
    return 0;
}
