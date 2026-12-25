#include "../decomp.h"

/* take a free block off its size-class list and clear the list's bitmap bits when the list empties */
static void sbh_clear_bit(uint32_t *header, uint32_t region, uint32_t group, uint32_t index) {
    uint32_t mask;
    if (index < 0x20) {
        mask = ~(0x80000000u >> (index & 31));
        FIELD(uint32_t, region, 0x44 + group * 4) &= mask;
        FIELD(uint8_t, region, index + 4) -= 1;
        if (FIELD(uint8_t, region, index + 4) == 0) header[0] &= mask;
    } else {
        mask = ~(0x80000000u >> ((index - 0x20) & 31));
        FIELD(uint32_t, region, 0xc4 + group * 4) &= mask;
        FIELD(uint8_t, region, index + 4) -= 1;
        if (FIELD(uint8_t, region, index + 4) == 0) header[1] &= mask;
    }
}

/* link a free block into its size-class list, counting it and setting the bitmap bits */
static void sbh_insert(uint32_t *header, uint32_t region, uint32_t group, uint32_t head, uint32_t node, uint32_t index) {
    uint8_t old_count;
    FIELD(uint32_t, node, 4) = FIELD(uint32_t, head, 4);
    FIELD(uint32_t, node, 8) = head;
    FIELD(uint32_t, head, 4) = node;
    FIELD(uint32_t, FIELD(uint32_t, node, 4), 8) = node;
    if (FIELD(uint32_t, node, 4) == FIELD(uint32_t, node, 8)) {
        old_count = FIELD(uint8_t, region, index + 4);
        FIELD(uint8_t, region, index + 4) = (uint8_t)(old_count + 1);
        if (index < 0x20) {
            if (old_count == 0) header[0] |= 0x80000000u >> (index & 31);
            FIELD(uint32_t, region, 0x44 + group * 4) |= 0x80000000u >> (index & 31);
        } else {
            if (old_count == 0) header[1] |= 0x80000000u >> ((index - 0x20) & 31);
            FIELD(uint32_t, region, 0xc4 + group * 4) |= 0x80000000u >> ((index - 0x20) & 31);
        }
    }
}

/* small block heap: try to resize a block in place */
GAME_FN(0x5caace, CDECLCALL, uint32_t, Sbh_ResizeBlock, (uint32_t *header, uint32_t block, int32_t newsize)) {
    uint32_t region = header[4];
    int32_t want = (int32_t)(((uint32_t)newsize + 0x17) & 0xfffffff0u);
    uint32_t group = (block - header[3]) >> 15;
    uint32_t heads = group * 0x204 + 0x144 + region;
    int32_t size = FIELD(int32_t, block, -4) - 1;
    uint32_t next = block + size - 4;
    uint32_t next_size = FIELD(uint32_t, next, 0);
    uint32_t index;

    if (want > size) {
        int32_t rest;
        uint32_t node;
        if ((next_size & 1) != 0 || (int32_t)(next_size + size) < want) return 0;
        index = ((int32_t)next_size >> 4) - 1;
        if (index > 0x3f) index = 0x3f;
        if (FIELD(uint32_t, next, 4) == FIELD(uint32_t, next, 8))
            sbh_clear_bit(header, region, group, index);
        FIELD(uint32_t, FIELD(uint32_t, next, 8), 4) = FIELD(uint32_t, next, 4);
        FIELD(uint32_t, FIELD(uint32_t, next, 4), 8) = FIELD(uint32_t, next, 8);
        rest = (int32_t)(next_size + (uint32_t)(size - want));
        if (rest > 0) {
            index = ((uint32_t)rest >> 4) - 1;
            index = (uint32_t)(rest >> 4) - 1;
            node = block - 4 + want;
            if (index > 0x3f) index = 0x3f;
            sbh_insert(header, region, group, heads + index * 8, node, index);
            FIELD(int32_t, node, 0) = rest;
            FIELD(int32_t, node + rest - 4, 0) = rest;
        }
        FIELD(uint32_t, block, -4) = (uint32_t)want + 1;
        FIELD(uint32_t, block - 8 + want, 0) = (uint32_t)want + 1;
    } else if (want < size) {
        uint32_t node;
        int32_t left = size - want;
        uint32_t next_index;
        FIELD(uint32_t, block, -4) = (uint32_t)want + 1;
        node = block - 4 + want;
        index = (uint32_t)(left >> 4) - 1;
        FIELD(uint32_t, node, -4) = (uint32_t)want + 1;
        if (index > 0x3f) index = 0x3f;
        if ((next_size & 1) == 0) {
            next_index = (uint32_t)((int32_t)next_size >> 4) - 1;
            if (next_index > 0x3f) next_index = 0x3f;
            if (FIELD(uint32_t, next, 4) == FIELD(uint32_t, next, 8))
                sbh_clear_bit(header, region, group, next_index);
            FIELD(uint32_t, FIELD(uint32_t, next, 8), 4) = FIELD(uint32_t, next, 4);
            FIELD(uint32_t, FIELD(uint32_t, next, 4), 8) = FIELD(uint32_t, next, 8);
            left = (int32_t)((uint32_t)left + next_size);
            index = (uint32_t)(left >> 4) - 1;
            if (index > 0x3f) index = 0x3f;
        }
        sbh_insert(header, region, group, heads + index * 8, node, index);
        FIELD(int32_t, node, 0) = left;
        FIELD(int32_t, node + left - 4, 0) = left;
    }
    return 1;
}
