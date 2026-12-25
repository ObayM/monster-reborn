#include "../decomp.h"

/* Calls a helper and then tail-calls the next routine. */
GAME_FN(0x546300, CDECLCALL, uint32_t, sub_546300, (void)) {
    CALL(sub_546310);
    return CALL(sub_546320);
}
