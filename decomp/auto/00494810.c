#include "../decomp.h"

/* if the flag byte is set, release the resource pointed to at offset 4 */
GAME_FN(0x494810, THISCALL, void, sub_494810, (char *self)) {
    if (*self != '\0') {
        CALL_CDECL(0x54a2d0, *(uint32_t *)(self + 4));
    }
}
