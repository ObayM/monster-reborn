#include "../decomp.h"

/* passes a callback (LAB_004a6a10) to the registrar at 0x5c387c */
GAME_FN(0x4a6a00, CDECLCALL, uint32_t, sub_4a6a00, (void)) {
    return CALL_CDECL(0x5c387c, 0x4a6a10);
}
