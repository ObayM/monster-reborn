#include "../decomp.h"

/* if the flag byte is set, release the resource pointed to at offset 4 */
GAME_FN(0x494810, THISCALL, void, ThreadTable_FreeSlot, (char *self)) {
    if (*self != '\0') {
        CALL(Mem_Free, *(uint32_t *)(self + 4));
    }
}
