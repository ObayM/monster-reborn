#include "../decomp.h"

/* at exit: deletes the critical section of CritSec_Enter, if there is one */
GAME_FN(0x5c1eab, CDECLCALL, void, DeleteLock_5c1eab, (void)) {
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da1dc), (void *)0xa538e8, 3) == 2) CALL_STD(GAME_VAR(uint32_t, 0x5da200), (void *)0xa538d0);
}
