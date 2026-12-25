#include "../decomp.h"

GAME_FN(0x5b4fb0, CDECLCALL, uint32_t, Cpu_WantsMonsterReincarnation, (const uint8_t *param_1)) {
    uint32_t id = (uint32_t)*(const uint16_t *)(param_1 + 0);
    uint32_t card = CALL(Card_Kind, id, 0);
    uint32_t flag = (uint32_t)param_1[2] & 1;
    uint32_t result = CALL(Selection_Build, flag, card, 0);
    return (int32_t)result > 0 ? 1u : 0u;
}
