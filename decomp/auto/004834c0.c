#include "../decomp.h"

/* True while the loaded data came from another file. */
GAME_FN(0x4834c0, CDECLCALL, uint32_t, Save_IsReadOnly, (void)) {
    return FIELD(uint8_t, SaveFile_Instance, 0x31);
}
