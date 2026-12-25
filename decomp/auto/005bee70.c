#include "../decomp.h"

/* On its way to the card picked with the keys. */
GAME_FN(0x5bee70, CDECLCALL, uint32_t, Pointer_IsMoving, (void)) {
    return FIELD(uint8_t, Pointer_Object, 0x40);
}
