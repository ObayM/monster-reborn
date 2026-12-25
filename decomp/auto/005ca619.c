#include "../decomp.h"

/* small block heap allocator: allocates a block from the sbh region headers (MSVC CRT __sbh_alloc_block) */
GAME_FN(0x5ca619, CDECLCALL, uint32_t, Sbh_AllocBlock, (uint32_t n)) {
    uint32_t *hdrEnd = GAME_VAR(uint32_t *, ADDR(Sbh_Regions)) + GAME_VAR(int32_t, ADDR(Sbh_RegionCount)) * 5;
    uint32_t size = (n + 0x17) & 0xfffffff0u;
    int32_t ind = ((int32_t)size >> 4) - 1;
    uint32_t mA, mB;
    uint32_t *p;
    uint32_t *r;
    uint32_t *grp;
    uint32_t *blk;
    int32_t g, idx, sz, newInd;
    uint32_t v, old;

    if (ind < 0x20) {
        mA = 0xffffffffu >> (ind & 31);
        mB = 0xffffffffu;
    } else {
        mA = 0;
        mB = 0xffffffffu >> ((ind - 0x20) & 31);
    }

    {
        uint32_t *scan = GAME_VAR(uint32_t *, ADDR(Sbh_ScanRegion));
        uint32_t *base = GAME_VAR(uint32_t *, ADDR(Sbh_Regions));
        p = scan;
        while (p < hdrEnd && (((p[1] & mB) | (p[0] & mA)) == 0))
            p += 5;
        if (p == hdrEnd) {
            p = base;
            while (p < scan && (((p[1] & mB) | (p[0] & mA)) == 0))
                p += 5;
            if (p == scan) {
                while (p < hdrEnd && p[2] == 0)
                    p += 5;
                if (p == hdrEnd) {
                    p = base;
                    while (p < scan && p[2] == 0)
                        p += 5;
                    if (p == scan) {
                        p = (uint32_t *)CALL(Sbh_AllocRegion);
                        if (p == NULL)
                            return 0;
                    }
                }
                v = CALL(Sbh_AllocGroup, p);
                *(uint32_t *)p[4] = v;
                if (*(int32_t *)p[4] == -1)
                    return 0;
            }
        }
    }

    GAME_VAR(uint32_t *, ADDR(Sbh_ScanRegion)) = p;
    r = (uint32_t *)p[4];
    g = (int32_t)r[0];
    if (g == -1 || (((r[g + 0x31] & mB) | (r[g + 0x11] & mA)) == 0)) {
        g = 0;
        if (((r[0x31] & mB) | (r[0x11] & mA)) == 0) {
            do {
                g++;
            } while (((r[0x31 + g] & mB) | (r[0x11 + g] & mA)) == 0);
        }
    }

    grp = (uint32_t *)((char *)r + g * 0x204 + 0x144);
    idx = 0;
    v = r[g + 0x11] & mA;
    if (v == 0) {
        v = r[g + 0x31] & mB;
        idx = 0x20;
    }
    while ((int32_t)v >= 0) {
        v <<= 1;
        idx++;
    }

    blk = *(uint32_t **)((char *)grp + idx * 8 + 4);
    sz = (int32_t)blk[0] - (int32_t)size;
    newInd = (sz >> 4) - 1;
    if (newInd > 0x3f)
        newInd = 0x3f;

    if (newInd != idx) {
        if (blk[1] == blk[2]) {
            if (idx < 0x20) {
                uint32_t mask = ~(0x80000000u >> (idx & 31));
                uint8_t *pc = (uint8_t *)r + idx + 4;
                r[g + 0x11] = mask & r[g + 0x11];
                *pc = (uint8_t)(*pc - 1);
                if (*pc == 0)
                    p[0] &= mask;
            } else {
                uint32_t mask = ~(0x80000000u >> ((idx - 0x20) & 31));
                uint8_t *pc = (uint8_t *)r + idx + 4;
                r[g + 0x31] &= mask;
                *pc = (uint8_t)(*pc - 1);
                if (*pc == 0)
                    p[1] &= mask;
            }
        }
        ((uint32_t *)blk[2])[1] = blk[1];
        ((uint32_t *)blk[1])[2] = blk[2];
        if (sz != 0) {
            uint32_t *head = (uint32_t *)((char *)grp + newInd * 8);
            blk[1] = head[1];
            blk[2] = (uint32_t)head;
            head[1] = (uint32_t)blk;
            ((uint32_t *)blk[1])[2] = (uint32_t)blk;
            if (blk[1] == blk[2]) {
                uint8_t *pc = (uint8_t *)r + newInd + 4;
                uint8_t c = *pc;
                if (newInd < 0x20) {
                    *pc = (uint8_t)(c + 1);
                    if (c == 0)
                        p[0] |= 0x80000000u >> (newInd & 31);
                    r[g + 0x11] |= 0x80000000u >> (newInd & 31);
                } else {
                    *pc = (uint8_t)(c + 1);
                    if (c == 0)
                        p[1] |= 0x80000000u >> ((newInd - 0x20) & 31);
                    r[g + 0x31] |= 0x80000000u >> ((newInd - 0x20) & 31);
                }
            }
        }
    }
    if (sz != 0) {
        blk[0] = (uint32_t)sz;
        *(uint32_t *)((char *)blk + sz - 4) = (uint32_t)sz;
    }

    blk = (uint32_t *)((char *)blk + sz);
    blk[0] = size + 1;
    *(uint32_t *)((char *)blk + size - 4) = size + 1;

    old = grp[0];
    grp[0] = old + 1;
    if (old == 0 && p == GAME_VAR(uint32_t *, ADDR(Sbh_DeferredRegion)) && g == GAME_VAR(int32_t, ADDR(Sbh_DeferredGroup)))
        GAME_VAR(uint32_t *, ADDR(Sbh_DeferredRegion)) = NULL;

    r[0] = (uint32_t)g;
    return (uint32_t)((char *)blk + 4);
}
