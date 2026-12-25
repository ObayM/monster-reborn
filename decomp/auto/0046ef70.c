#include "../decomp.h"

/* sets two fields of the object from the caller's argument */
GAME_FN(0x46ef70, THISCALL, uint32_t, DeckCardInfo_SetCard, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x10) = value;
    FIELD(uint32_t, self, 0x350) = 0;
    return value;
}
