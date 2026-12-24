#include "../decomp.h"

/* Looks up a record sub-block and, when found, passes it to 0x43c710 */
GAME_FN(0x41cea0, CDECLCALL, uint32_t, sub_41cea0, (int32_t index, uint32_t kind)) {
    uint32_t subBlock = CALL_CDECL(0x41cf60, index, kind);
    if (subBlock != 0) {
        return CALL_THIS(0x43c710, subBlock);
    }
    return 0;
}
