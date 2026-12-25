#include "../decomp.h"

GAME_FN(0x5b4890, CDECLCALL, int32_t, Cpu_HasNoCopyOut, (uint8_t *param)) {
    uint32_t cardIndex = (uint32_t)(*(volatile uint16_t *)param);
    uint32_t cardId = CALL(Card_Kind, cardIndex);
    uint32_t flag = (uint32_t)(*((volatile uint8_t *)param + 2) & 1);
    uint32_t result = CALL(Field_CountKind, flag, cardId);
    uint8_t flags = *((volatile uint8_t *)param + 2);
    uint32_t threshold = ((uint32_t)(flags & 0x3e) <= 0x14) ? 1u : 0u;
    uint32_t diff = result - threshold;
    return (int32_t)diff <= 0;
}
