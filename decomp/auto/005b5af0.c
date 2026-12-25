#include "../decomp.h"

GAME_FN(0x5b5af0, CDECLCALL, uint32_t, Cpu_WantsCannonSoldier, (uint8_t *param)) {
    uint32_t side = *(uint8_t *)(param + 2) & 1;
    uint32_t count = CALL(Field_CountMonsters, side);
    uint32_t limit = (count * 125u) << 2;
    uint32_t idx = (-1u - side) & 1u;
    uint32_t threshold = GAME_VAR(uint16_t, ADDR(Player_LifePoints) + 3396u * idx);

    if ((int32_t)threshold > (int32_t)limit) {
        uint32_t result = CALL(Cpu_PickCheapTribute, side, 0xffffffffu, 0u);
        return (int32_t)result >= 0;
    }
    return 1;
}
