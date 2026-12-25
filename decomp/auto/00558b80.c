#include "../decomp.h"

/* calls FUN_005c387c with the address of a local label/callback and cleans the stack */
GAME_FN(0x558b80, CDECLCALL, uint32_t, sub_558b80, (void)) {
    return CALL(sub_5c387c, AT_Init_Once);
}
