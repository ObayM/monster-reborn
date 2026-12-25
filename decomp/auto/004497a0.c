#include "../decomp.h"

/* packs two byte arguments (second in high byte) into a dword at this+0x20 */
GAME_FN(0x4497a0, THISCALL, uint32_t, FieldView_SetMarkedZone, (void *self, uint32_t a, uint32_t b)) {
    uint32_t v = ((b & 0xff) << 8) | (a & 0xff);
    FIELD(uint32_t, self, 0x20) = v;
    return v;
}
