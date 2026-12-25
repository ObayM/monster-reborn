#include "../decomp.h"

/* CRT small-block heap: commit a new 32KB group in a region and initialise its headers and free lists */
GAME_FN(0x5ca9d3, CDECLCALL, int32_t, Sbh_AllocGroup, (uint32_t region)) {
    uint32_t groups = FIELD(uint32_t, region, 0x10);
    uint32_t mask = FIELD(uint32_t, region, 0x8);
    uint32_t group = 0;
    while ((int32_t)mask >= 0) {
        mask <<= 1;
        group++;
    }
    uint32_t list_head = group * 0x204 + groups + 0x144;
    uint32_t bucket = list_head;
    for (int i = 0; i < 0x3f; i++) {
        FIELD(uint32_t, bucket, 8) = bucket;
        FIELD(uint32_t, bucket, 4) = bucket;
        bucket += 8;
    }
    uint32_t group_base = (group << 15) + FIELD(uint32_t, region, 0xc);
    uint32_t allocated = WIN32(VirtualAlloc, group_base, 0x8000, 0x1000, 4);
    if (allocated == 0) {
        return -1;
    }
    uint32_t last_page = group_base + 0x7000;
    if (!(group_base > last_page)) {
        uint32_t page = group_base + 0x10;
        uint32_t next;
        do {
            FIELD(uint32_t, page, -8) = 0xffffffff;
            FIELD(uint32_t, page, 0xfec) = 0xffffffff;
            next = page + 0xffc;
            FIELD(uint32_t, page, -4) = 0xff0;
            FIELD(uint32_t, page, 0) = next;
            next = page - 0x1004;
            FIELD(uint32_t, page, 4) = next;
            FIELD(uint32_t, page, 0xfe8) = 0xff0;
            page += 0x1000;
            next = page - 0x10;
        } while (next <= last_page);
    }
    uint32_t entry = list_head + 0x1f8;
    uint32_t node = group_base + 0xc;
    FIELD(uint32_t, entry, 4) = node;
    FIELD(uint32_t, node, 8) = entry;
    node = last_page + 0xc;
    FIELD(uint32_t, entry, 8) = node;
    FIELD(uint32_t, node, 4) = entry;
    FIELD(uint32_t, groups, group * 4 + 0x44) = 0;
    FIELD(uint32_t, groups, group * 4 + 0xc4) = 1;
    uint8_t groups_used = FIELD(uint8_t, groups, 0x43);
    FIELD(uint8_t, groups, 0x43) = (uint8_t)(groups_used + 1);
    if (groups_used == 0) {
        FIELD(uint32_t, region, 4) |= 1;
    }
    FIELD(uint32_t, region, 0x8) &= ~(0x80000000u >> (group & 31));
    return (int32_t)group;
}
