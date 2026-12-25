#include "../decomp.h"

GAME_FN(0x5b5290, CDECLCALL, uint32_t, Cpu_WantsMrVolcano, (uint8_t *param))
{
    uint8_t *table = (uint8_t *)&GAME_VAR(uint32_t, Place_Card);
    uint32_t sel = 1u - (uint32_t)(param[2] & 1u);
    uint32_t base = sel * 0xd44u;
    uint32_t i;

    for (i = 0; i < 5u; ++i) {
        uint8_t *p = table + base + i * 0x90u;

        if ((*(uint32_t *)p & 0xfffu) != 0) {
            if ((p[6] & 2u) != 0) {
                if ((int32_t)CALL(Monster_Attack, sel, i) >= 0x708) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
