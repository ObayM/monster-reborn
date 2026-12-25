#include "../decomp.h"

/* validates an object flag and a key-table entry, then copies a 16-bit field between two objects */
GAME_FN(0x589c00, CDECLCALL, uint16_t, sub_589c00, (uint8_t *param_1, uint8_t *param_2))
{
    uint8_t *esi = param_1;
    if ((*(uint8_t *)(esi + 4) & 4) == 0) {
        if (CALL(Effect_TargetIsThere, esi, 0, &param_1) != 0) {
            uint32_t v = (uint32_t)param_1;
            uint32_t idx = (v & 1u) * 0x351u + ((v >> 8) & 0xffu) * 0x24u;
            uint32_t *table = &GAME_VAR(uint32_t, Place_Card);
            if ((table[idx] & 0xfffu) != 0) {
                *(uint16_t *)(param_2 + 6) = *(uint16_t *)(esi + 6);
            }
        }
    }
    return 0;
}
