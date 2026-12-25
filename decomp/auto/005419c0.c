#include "../decomp.h"

/* forwards an object buffer plus the object's data at +0x14 to the inner routine and returns the buffer */
GAME_FN(0x5419c0, THISCALL, uint32_t, GameFile_GetExtension, (uint8_t *self, uint32_t buf)) {
    CALL(Path_GetExtension, buf, (uint32_t)(self + 0x14));
    return buf;
}
