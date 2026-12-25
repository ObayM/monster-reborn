#include "../decomp.h"

/* at exit: deletes the critical section of CritSec_Enter, if there is one */
GAME_FN(0x5c1eab, CDECLCALL, void, CritSec_DeleteAtExit, (void)) {
    if (WIN32(InterlockedExchange, (void *)0xa538e8, 3) == 2) WIN32(DeleteCriticalSection, (void *)0xa538d0);
}
