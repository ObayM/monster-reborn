#include "../decomp.h"

/* atexit handler: destroys the CARD_IntID.bin file object */
GAME_FN(0x4024d0, CDECLCALL, uint32_t, CardIntIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardIntId_File);
}
