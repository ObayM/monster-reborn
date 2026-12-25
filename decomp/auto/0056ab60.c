#include "../decomp.h"

/* Adds a link to a place and returns the byte offset of its entry in the flat link table */
GAME_FN(0x56ab60, CDECLCALL, uint32_t, Place_AddLink, (uint32_t spot, uint32_t from, uint32_t link)) {
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t player = spot & 1;
    uint32_t base = place * 0x90 + player * 0xd44;
    volatile uint16_t *count = (volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + base);
    uint32_t offset = ((uint32_t)*count + base / 2) * 2;

    *(volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkFrom) + offset) = (uint16_t)from;
    *(volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkKind) + offset) = (uint16_t)link;
    *count = *count + 1;
    return offset;
}
