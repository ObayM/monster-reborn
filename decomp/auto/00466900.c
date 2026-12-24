#include "../decomp.h"

/* initializes three entries by calling sub_466290 */
GAME_FN(0x466900, THISCALL, void, sub_466900, (uint32_t self)) {
    int i = 0;
    do {
        CALL_THIS(0x466290, self, i, 0, 0);
        i = i + 1;
    } while (i < 3);
}
