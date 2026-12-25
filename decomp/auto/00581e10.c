#include "../decomp.h"

GAME_FN(0x581e10, CDECLCALL, uint32_t, CanUse_SealOfTheAncients, (uint8_t *arg))
{
    uint32_t sel = (uint32_t)(arg[2] & 1u);

    if (*(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + sel * 0xd44u) > 1000u) {
        uint32_t sel2 = (0xffffffffu - sel) & 1u;
        uint8_t *scan = (uint8_t *)ADDR(Place_Flags) + sel2 * 0xd44u;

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
