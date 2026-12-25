#include "../decomp.h"

/* small block heap allocator: allocates a block from the sbh region headers (MSVC CRT __sbh_alloc_block) */
GAME_FN(0x5ca619, CDECLCALL, uint32_t, Sbh_AllocBlock, (uint32_t n)) {
    uint32_t *hdrEnd = GAME_VAR(uint32_t *, ADDR(Sbh_Regions)) + GAME_VAR(int32_t, ADDR(Sbh_RegionCount)) * 5;
    uint32_t size = (n + 0x17) & 0xfffffff0u;
    int32_t ind = ((int32_t)size >> 4) - 1;
    uint32_t maskLo, maskHi;
    uint32_t *hdr;
    uint32_t *groups;
    uint32_t *group;
    uint32_t *block;
    int32_t grpInd, listInd, left, newListInd;
    uint32_t bits, oldCount;

    if (ind < 0x20) {
        maskLo = 0xffffffffu >> (ind & 31);
        maskHi = 0xffffffffu;
    } else {
        maskLo = 0;
        maskHi = 0xffffffffu >> ((ind - 0x20) & 31);
    }

    {
        uint32_t *scan = GAME_VAR(uint32_t *, ADDR(Sbh_ScanRegion));
        uint32_t *base = GAME_VAR(uint32_t *, ADDR(Sbh_Regions));
        hdr = scan;
        while (hdr < hdrEnd && (((hdr[1] & maskHi) | (hdr[0] & maskLo)) == 0))
            hdr += 5;
        if (hdr == hdrEnd) {
            hdr = base;
            while (hdr < scan && (((hdr[1] & maskHi) | (hdr[0] & maskLo)) == 0))
                hdr += 5;
            if (hdr == scan) {
                while (hdr < hdrEnd && hdr[2] == 0)
                    hdr += 5;
                if (hdr == hdrEnd) {
                    hdr = base;
                    while (hdr < scan && hdr[2] == 0)
                        hdr += 5;
                    if (hdr == scan) {
                        hdr = (uint32_t *)CALL(Sbh_AllocRegion);
                        if (hdr == NULL)
                            return 0;
                    }
                }
                bits = CALL(Sbh_AllocGroup, hdr);
                *(uint32_t *)hdr[4] = bits;
                if (*(int32_t *)hdr[4] == -1)
                    return 0;
            }
        }
    }

    GAME_VAR(uint32_t *, ADDR(Sbh_ScanRegion)) = hdr;
    groups = (uint32_t *)hdr[4];
    grpInd = (int32_t)groups[0];
    if (grpInd == -1 || (((groups[grpInd + 0x31] & maskHi) | (groups[grpInd + 0x11] & maskLo)) == 0)) {
        grpInd = 0;
        if (((groups[0x31] & maskHi) | (groups[0x11] & maskLo)) == 0) {
            do {
                grpInd++;
            } while (((groups[0x31 + grpInd] & maskHi) | (groups[0x11 + grpInd] & maskLo)) == 0);
        }
    }

    group = (uint32_t *)((char *)groups + grpInd * 0x204 + 0x144);
    listInd = 0;
    bits = groups[grpInd + 0x11] & maskLo;
    if (bits == 0) {
        bits = groups[grpInd + 0x31] & maskHi;
        listInd = 0x20;
    }
    while ((int32_t)bits >= 0) {
        bits <<= 1;
        listInd++;
    }

    block = *(uint32_t **)((char *)group + listInd * 8 + 4);
    left = (int32_t)block[0] - (int32_t)size;
    newListInd = (left >> 4) - 1;
    if (newListInd > 0x3f)
        newListInd = 0x3f;

    if (newListInd != listInd) {
        if (block[1] == block[2]) {
            if (listInd < 0x20) {
                uint32_t mask = ~(0x80000000u >> (listInd & 31));
                uint8_t *pc = (uint8_t *)groups + listInd + 4;
                groups[grpInd + 0x11] = mask & groups[grpInd + 0x11];
                *pc = (uint8_t)(*pc - 1);
                if (*pc == 0)
                    hdr[0] &= mask;
            } else {
                uint32_t mask = ~(0x80000000u >> ((listInd - 0x20) & 31));
                uint8_t *pc = (uint8_t *)groups + listInd + 4;
                groups[grpInd + 0x31] &= mask;
                *pc = (uint8_t)(*pc - 1);
                if (*pc == 0)
                    hdr[1] &= mask;
            }
        }
        ((uint32_t *)block[2])[1] = block[1];
        ((uint32_t *)block[1])[2] = block[2];
        if (left != 0) {
            uint32_t *head = (uint32_t *)((char *)group + newListInd * 8);
            block[1] = head[1];
            block[2] = (uint32_t)head;
            head[1] = (uint32_t)block;
            ((uint32_t *)block[1])[2] = (uint32_t)block;
            if (block[1] == block[2]) {
                uint8_t *pc = (uint8_t *)groups + newListInd + 4;
                uint8_t count = *pc;
                if (newListInd < 0x20) {
                    *pc = (uint8_t)(count + 1);
                    if (count == 0)
                        hdr[0] |= 0x80000000u >> (newListInd & 31);
                    groups[grpInd + 0x11] |= 0x80000000u >> (newListInd & 31);
                } else {
                    *pc = (uint8_t)(count + 1);
                    if (count == 0)
                        hdr[1] |= 0x80000000u >> ((newListInd - 0x20) & 31);
                    groups[grpInd + 0x31] |= 0x80000000u >> ((newListInd - 0x20) & 31);
                }
            }
        }
    }
    if (left != 0) {
        block[0] = (uint32_t)left;
        *(uint32_t *)((char *)block + left - 4) = (uint32_t)left;
    }

    block = (uint32_t *)((char *)block + left);
    block[0] = size + 1;
    *(uint32_t *)((char *)block + size - 4) = size + 1;

    oldCount = group[0];
    group[0] = oldCount + 1;
    if (oldCount == 0 && hdr == GAME_VAR(uint32_t *, ADDR(Sbh_DeferredRegion)) && grpInd == GAME_VAR(int32_t, ADDR(Sbh_DeferredGroup)))
        GAME_VAR(uint32_t *, ADDR(Sbh_DeferredRegion)) = NULL;

    groups[0] = (uint32_t)grpInd;
    return (uint32_t)((char *)block + 4);
}
