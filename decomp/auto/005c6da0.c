#include "../decomp.h"

/* initializes a structure: sets callback pointer at 0x50 and a state field at 0x14 */
GAME_FN(0x5c6da0, CDECLCALL, void, Crt_InitPtd, (int param_1)) {
    *(uint32_t *)(param_1 + 0x50) = 0x5f1ec8;
    *(uint32_t *)(param_1 + 0x14) = 1;
}
