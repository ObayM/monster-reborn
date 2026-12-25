#include "../decomp.h"

/* clears a global 32-bit flag/state variable */
GAME_FN(0x54a1c0, CDECLCALL, void, Mem_DropLockPointer, (void)) {
    Mem_LockPointer = 0;
}
