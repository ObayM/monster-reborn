#include "../decomp.h"

/* one-time destruction of the static hand position table when the program exits */
GAME_FN(0x45c110, CDECLCALL, void, Hand_DestroyPositions, (void)) {
    uint8_t flags = Hand_PositionsInit;
    if (flags & 1) return;
    Hand_PositionsInit = flags | 1;
    CALL(Array_DestructEach, ADDR(Hand_Positions), 0x10, 2, AT_Vector_Free);
}
