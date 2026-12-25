#include "../decomp.h"

/* atexit handler: destroys the CARD_Pack.bin file object */
GAME_FN(0x402530, CDECLCALL, uint32_t, CardPackFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardPack_File);
}
