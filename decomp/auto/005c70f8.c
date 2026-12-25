#include "../decomp.h"

/* takes the CRT lock that guards the exit handler list */
GAME_FN(0x5c70f8, CDECLCALL, uint32_t, Crt_LockExit, (void)) {
    return CALL(Crt_Lock, 0xd);
}
