#include "../decomp.h"

/* atexit handler: destroys the CARD_ID.bin file object */
GAME_FN(0x402450, CDECLCALL, uint32_t, CardIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardId_File);
}
