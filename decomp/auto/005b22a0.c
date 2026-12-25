#include "../decomp.h"

GAME_FN(0x5b22a0, CDECLCALL, uint32_t, Cpu_WantsAquaChorus, (uint8_t *param_1)) {
    uint32_t offset = 0;
    uint32_t i = 0;

    do {
        uint32_t bit = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1);
        uint32_t idx = offset + bit * 0xd44;

        if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + idx) & 0xfff) != 0 &&
            (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + idx) & 2) != 0) {
            int32_t ret = (int32_t)CALL(Field_CountSameName, bit, i);
            if (ret > 0) {
                return 1;
            }
        }

        offset += 0x90;
        i++;
    } while (offset < 0x2d0);

    return 0;
}
