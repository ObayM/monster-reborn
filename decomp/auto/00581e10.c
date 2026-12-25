#include "../decomp.h"

/* Checks a per-mode counter and scans up to 11 entries for an active unflagged slot */
GAME_FN(0x581e10, CDECLCALL, uint32_t, sub_581e10, (uint8_t *arg))
{
    uint32_t sel = (uint32_t)(arg[2] & 1u);

    if (*(uint16_t *)((uint8_t *)Player_LifePoints + sel * 0xd44u) > 1000u) {
        uint32_t sel2 = (0xffffffffu - sel) & 1u;
        uint8_t *scan = (uint8_t *)Place_Flags + sel2 * 0xd44u;

        for (uint32_t i = 0; i <= 0xau; ++i) {
            if ((*(uint32_t *)(scan - 6) & 0xfffu) != 0u) {
                if ((scan[0] & 0x2u) == 0u) {
                    return 1u;
                }
            }
            scan += 0x90;
        }
    }

    return 0u;
}
