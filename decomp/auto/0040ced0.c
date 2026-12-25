#include "../decomp.h"

/* Updates a few global 16-bit state words from the two input words. */
GAME_FN(0x40ced0, CDECLCALL, uint32_t, CardAnim_Swap, (const uint16_t *p1, const uint16_t *p2)) {
    uint16_t w = CardAnim_State;
    uint16_t intermediate = (uint16_t)((w & 0xff0d) | 0x000c);
    CardAnim_State = intermediate;

    uint16_t v1 = *p1;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = v1;

    uint16_t b = CardAnim_State;
    uint16_t v2 = *p2;
    CardAnim_To = v2;

    uint16_t final_low = (uint16_t)((((uint32_t)(b & 0x00ff)) & 0x00fe) | 0x0001);
    CardAnim_State = final_low;

    return (uint32_t)p2;
}
