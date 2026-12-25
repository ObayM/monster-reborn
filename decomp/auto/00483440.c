#include "../decomp.h"

/* calls SaveFile_Read with (this+0x34, 1); on failure clears the byte at this+0x31 and returns 0, else returns 1 */
GAME_FN(0x483440, THISCALL, uint32_t, SaveFile_Load, (uint8_t *self)) {
    uint32_t r = CALL(SaveFile_Read, self, (uint32_t)(self + 0x34), 1);
    if (r == 0) {
        FIELD(uint8_t, self, 0x31) = 0;
        return 0;
    }
    return 1;
}
