#include "../decomp.h"

/* registers the function pointer CardIndexFile_Destroy via the runtime routine at Exit_Register (likely an atexit/init hook) */
GAME_FN(0x401e00, CDECLCALL, uint32_t, CardIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardIndexFile_Destroy);
}
