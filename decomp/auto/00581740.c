#include "../decomp.h"

/* checks whether any of two slot queries find a match */
GAME_FN(0x581740, CDECLCALL, uint32_t, CheckSlots_581740, (void)) {
    uint32_t a = CALL(Field_CountMonstersIf, 1u, 1, 0);
    uint32_t b = CALL(Field_CountMonstersIf, 0u, 1, 0);
    return (a + b) != 0;
}
