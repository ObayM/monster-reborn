#include "../decomp.h"

/* adds a 16-bit pair to the two tables selected by bits 0 and 8..15 of param1 */
GAME_FN(0x56ab60, CDECLCALL, uint32_t, sub_56ab60, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t hi = (param1 >> 8) & 0xffu;
    uint32_t sel = param1 & 1u;
    uint32_t countAddr = Place_LinkCount + hi * 144u + sel * 3396u;

    uint16_t count = *(volatile uint16_t *)countAddr;
    uint32_t index = (uint32_t)count + hi * 72u + sel * 1698u;
    uint32_t offset = index * 2u;

    *(volatile uint16_t *)(Place_LinkFrom + offset) = (uint16_t)param2;
    *(volatile uint16_t *)(Place_LinkKind + offset) = (uint16_t)param3;
    *(volatile uint16_t *)countAddr = (uint16_t)(*(volatile uint16_t *)countAddr + 1u);

    return offset;
}
