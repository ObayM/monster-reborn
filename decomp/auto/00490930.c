#include "../decomp.h"

/* one-shot initializer that invokes 0x496650 on the global object at 0x5f3458 */
GAME_FN(0x490930, CDECLCALL, void, LazyInit_490930, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f3450);
    if ((guard & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f3450) = (uint8_t)(guard | 1);
        CALL_THIS(0x496650, (void *)0x5f3458);
    }
}
