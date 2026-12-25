#include "../decomp.h"

/* the cards in the places of the mask (16 bits per player), destroyed by this player's card */
GAME_FN(0x5777f0, CDECLCALL, uint32_t, Field_Destroy, (uint32_t flag, uint32_t value, uint32_t arg)) {
    volatile uint8_t buf[0x14];
    FIELD(uint32_t, buf, 4) = 0;
    FIELD(uint16_t, buf, 0) = (uint16_t)value;
    FIELD(uint16_t, buf, 2) = (uint16_t)(flag & 1);
    FIELD(uint32_t, buf, 8) = 0;
    FIELD(uint32_t, buf, 0xc) = 0;
    FIELD(uint32_t, buf, 0x10) = 0;
    return CALL(Field_SendCards, (uint32_t)(uintptr_t)buf, arg, 0xe, 2);
}
