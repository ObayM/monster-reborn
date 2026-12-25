#include "../decomp.h"

/* constructs the global card name file object */
GAME_FN(0x401db0, CDECLCALL, uint32_t, CardNameFile_Construct, (void)) {
    return CALL(GameFile_Construct, &CardName_File);
}
