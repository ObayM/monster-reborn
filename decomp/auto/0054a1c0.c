#include "../decomp.h"

/* clears the pointer to the memory pool lock */
GAME_FN(0x54a1c0, CDECLCALL, void, Mem_DropLockPointer, (void)) {
    Mem_LockPointer = 0;
}
