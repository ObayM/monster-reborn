#include "../decomp.h"

/* returns a zero-extended byte field at offset 0x31 of the object held in global SaveFile_Instance */
GAME_FN(0x4834c0, CDECLCALL, uint32_t, Save_IsReadOnly, (void)) {
    uint32_t obj = (uint32_t)SaveFile_Instance;
    return *(uint8_t *)(obj + 0x31);
}
