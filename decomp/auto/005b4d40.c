#include "../decomp.h"

GAME_FN(0x5b4d40, CDECLCALL, uint32_t, Cpu_WantsMesmericControl, (uint8_t *param)) {
    uint32_t b = (*(volatile uint8_t *)(param + 2)) & 1u;
    if (CALL(Player_HasMark, 1u - b, 0x3ca) != 0) {
        return 0;
    }

    b = (*(volatile uint8_t *)(param + 2)) & 1u;
    uint32_t threshold = CALL(Cpu_GetBestStat, b, b, 0xffffffffu, 1, 0);

    uint32_t esi = 0;
    uint32_t idx = 0;
    do {
        uint32_t bb = (*(volatile uint8_t *)(param + 2)) & 1u;
        uint32_t a = (0u - bb - 1u) & 1u;
        uint32_t off = esi + a * 0xd44u;

        if ((*(uint32_t *)(ADDR(Place_Card) + off) & 0xfffu) != 0 &&
            (*(uint8_t *)(ADDR(Place_Flags) + off) & 1u) == 0) {
            uint32_t r = CALL(Monster_Attack, a, idx);
            if ((int32_t)r < (int32_t)threshold) {
                return 1;
            }
        }

        esi += 0x90u;
        idx++;
    } while (esi < 0x2d0u);

    return 0;
}
