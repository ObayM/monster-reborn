#include "../decomp.h"

/* Starts the swap animation between the two spot words given. */
GAME_FN(0x40ced0, CDECLCALL, uint32_t, CardAnim_Swap, (const uint16_t *from_spot, const uint16_t *to_spot)) {
    CardAnim_State = (CardAnim_State & 0xff0d) | 0x000c;

    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from_spot;

    uint16_t state = CardAnim_State;
    CardAnim_To = *to_spot;
    CardAnim_State = (state & 0x00fe) | 1;

    return (uint32_t)(uintptr_t)to_spot;
}
