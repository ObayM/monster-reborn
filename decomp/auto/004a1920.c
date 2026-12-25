#include "../decomp.h"

/* copies masked pixel rows from one surface to another, following the surface's per-row/column stepping */
static uint32_t Sub4a1920_Load32(uint32_t addr) {
    return *(const uint32_t *)(uintptr_t)addr;
}
static void Sub4a1920_Store32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

GAME_FN(0x4a1920, THISCALL, uint32_t, Canvas_FlipRgb, (uint8_t *self, uint8_t *a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t obj8 = FIELD(uint32_t, a1, 0x8);
    uint32_t r = CALL(Canvas_ClipFlipBlit, self, a1, a2, a3, a4, a5, a6);
    if (r != 0) {
        return 0;
    }

    uint32_t rows = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t cols = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t iVar16 = FIELD(uint32_t, self, 0x28) - (cols << 2);
    uint32_t iVar2 = Sub4a1920_Load32(obj8 + 0x28);
    uint32_t iVar8 = FIELD(uint32_t, self, 0x70);
    uint32_t iVar10 = FIELD(uint32_t, self, 0x6c) * iVar2 + iVar8 * 4 + Sub4a1920_Load32(obj8 + 0x8);
    uint32_t puVar14 = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                     + FIELD(uint32_t, self, 0x78) * 4 + FIELD(uint32_t, self, 0x8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t p68 = FIELD(uint32_t, self, 0x68);
        uint32_t t = ((p68 << 30) - p68) + iVar8;
        uint32_t delta = iVar2 + (t << 2);
        uint32_t esi = iVar10;
        uint32_t edi = puVar14;
        uint32_t rc = rows;
        do {
            uint32_t cc = cols;
            do {
                uint32_t v = Sub4a1920_Load32(esi - 4);
                esi -= 4;
                Sub4a1920_Store32(edi, v & 0xffffffu);
                edi += 4;
                cc--;
            } while (cc != 0);
            edi += iVar16;
            esi += delta;
            rc--;
        } while (rc != 0);
    } else {
        uint32_t x98 = FIELD(uint32_t, self, 0x98);
        uint32_t neg98x4 = (0u - x98) << 2;
        uint32_t iVar3x2 = FIELD(uint32_t, self, 0xa8) * iVar2;
        uint32_t uVar4 = FIELD(uint32_t, self, 0x8c);
        uint32_t uVar5 = FIELD(uint32_t, self, 0x90);
        uint32_t sub94 = FIELD(uint32_t, self, 0x94);
        uint32_t row0 = FIELD(uint32_t, self, 0x9c);
        uint32_t rowInc = FIELD(uint32_t, self, 0xa0);
        uint32_t subA4 = FIELD(uint32_t, self, 0xa4);
        uint32_t edi = puVar14;
        uint32_t rowAcc = row0;
        uint32_t base = iVar10;
        uint32_t rc = rows;
        do {
            uint32_t cur = base;
            uint32_t colAcc = uVar4;
            uint32_t cc = cols;
            do {
                uint32_t v = Sub4a1920_Load32(cur - 4);
                cur += neg98x4;
                v &= 0xffffffu;
                Sub4a1920_Store32(edi, v);
                edi += 4;
                uint32_t sum = colAcc + uVar5;
                uint32_t carry = (sum < colAcc);
                colAcc = sum;
                if (carry) {
                    cur -= 4;
                    colAcc -= sub94;
                }
                cc--;
            } while (cc != 0);
            edi += iVar16;
            uint32_t newbase = base + iVar3x2;
            uint32_t rsum = rowAcc + rowInc;
            uint32_t rcarry = (rsum < rowAcc);
            rowAcc = rsum;
            if (rcarry) {
                newbase += iVar2;
                rowAcc -= subA4;
            }
            base = newbase;
            rc--;
        } while (rc != 0);
    }
    return 0;
}
