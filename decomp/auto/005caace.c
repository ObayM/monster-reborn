#include "../decomp.h"

static void sbh_clear_bit_5caace(uint32_t *hdr, uint32_t region, uint32_t grp, uint32_t idx) {
    uint32_t m;
    if (idx < 0x20) {
        m = ~(0x80000000u >> (idx & 31));
        FIELD(uint32_t, region, 0x44 + grp * 4) &= m;
        FIELD(uint8_t, region, idx + 4) -= 1;
        if (FIELD(uint8_t, region, idx + 4) == 0) hdr[0] &= m;
    } else {
        m = ~(0x80000000u >> ((idx - 0x20) & 31));
        FIELD(uint32_t, region, 0xc4 + grp * 4) &= m;
        FIELD(uint8_t, region, idx + 4) -= 1;
        if (FIELD(uint8_t, region, idx + 4) == 0) hdr[1] &= m;
    }
}

static void sbh_insert_5caace(uint32_t *hdr, uint32_t region, uint32_t grp, uint32_t head, uint32_t node, uint32_t idx) {
    uint8_t old;
    FIELD(uint32_t, node, 4) = FIELD(uint32_t, head, 4);
    FIELD(uint32_t, node, 8) = head;
    FIELD(uint32_t, head, 4) = node;
    FIELD(uint32_t, FIELD(uint32_t, node, 4), 8) = node;
    if (FIELD(uint32_t, node, 4) == FIELD(uint32_t, node, 8)) {
        old = FIELD(uint8_t, region, idx + 4);
        FIELD(uint8_t, region, idx + 4) = (uint8_t)(old + 1);
        if (idx < 0x20) {
            if (old == 0) hdr[0] |= 0x80000000u >> (idx & 31);
            FIELD(uint32_t, region, 0x44 + grp * 4) |= 0x80000000u >> (idx & 31);
        } else {
            if (old == 0) hdr[1] |= 0x80000000u >> ((idx - 0x20) & 31);
            FIELD(uint32_t, region, 0xc4 + grp * 4) |= 0x80000000u >> ((idx - 0x20) & 31);
        }
    }
}

/* small block heap: try to resize a block in place */
GAME_FN(0x5caace, CDECLCALL, uint32_t, Sbh_ResizeBlock_5caace, (uint32_t *hdr, uint32_t pv, int32_t newsize)) {
    uint32_t region = hdr[4];
    int32_t want = (int32_t)(((uint32_t)newsize + 0x17) & 0xfffffff0u);
    uint32_t grp = (pv - hdr[3]) >> 15;
    uint32_t heads = grp * 0x204 + 0x144 + region;
    int32_t cur = FIELD(int32_t, pv, -4) - 1;
    uint32_t nb = pv + cur - 4;
    uint32_t nsz = FIELD(uint32_t, nb, 0);
    uint32_t idx;

    if (want > cur) {
        int32_t rem;
        uint32_t node;
        if ((nsz & 1) != 0 || (int32_t)(nsz + cur) < want) return 0;
        idx = ((int32_t)nsz >> 4) - 1;
        if (idx > 0x3f) idx = 0x3f;
        if (FIELD(uint32_t, nb, 4) == FIELD(uint32_t, nb, 8))
            sbh_clear_bit_5caace(hdr, region, grp, idx);
        FIELD(uint32_t, FIELD(uint32_t, nb, 8), 4) = FIELD(uint32_t, nb, 4);
        FIELD(uint32_t, FIELD(uint32_t, nb, 4), 8) = FIELD(uint32_t, nb, 8);
        rem = (int32_t)(nsz + (uint32_t)(cur - want));
        if (rem > 0) {
            idx = ((uint32_t)rem >> 4) - 1;
            idx = (uint32_t)(rem >> 4) - 1;
            node = pv - 4 + want;
            if (idx > 0x3f) idx = 0x3f;
            sbh_insert_5caace(hdr, region, grp, heads + idx * 8, node, idx);
            FIELD(int32_t, node, 0) = rem;
            FIELD(int32_t, node + rem - 4, 0) = rem;
        }
        FIELD(uint32_t, pv, -4) = (uint32_t)want + 1;
        FIELD(uint32_t, pv - 8 + want, 0) = (uint32_t)want + 1;
    } else if (want < cur) {
        uint32_t node;
        int32_t left = cur - want;
        uint32_t i2;
        FIELD(uint32_t, pv, -4) = (uint32_t)want + 1;
        node = pv - 4 + want;
        idx = (uint32_t)(left >> 4) - 1;
        FIELD(uint32_t, node, -4) = (uint32_t)want + 1;
        if (idx > 0x3f) idx = 0x3f;
        if ((nsz & 1) == 0) {
            i2 = (uint32_t)((int32_t)nsz >> 4) - 1;
            if (i2 > 0x3f) i2 = 0x3f;
            if (FIELD(uint32_t, nb, 4) == FIELD(uint32_t, nb, 8))
                sbh_clear_bit_5caace(hdr, region, grp, i2);
            FIELD(uint32_t, FIELD(uint32_t, nb, 8), 4) = FIELD(uint32_t, nb, 4);
            FIELD(uint32_t, FIELD(uint32_t, nb, 4), 8) = FIELD(uint32_t, nb, 8);
            left = (int32_t)((uint32_t)left + nsz);
            idx = (uint32_t)(left >> 4) - 1;
            if (idx > 0x3f) idx = 0x3f;
        }
        sbh_insert_5caace(hdr, region, grp, heads + idx * 8, node, idx);
        FIELD(int32_t, node, 0) = left;
        FIELD(int32_t, node + left - 4, 0) = left;
    }
    return 1;
}
