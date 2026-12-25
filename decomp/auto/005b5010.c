#include "../decomp.h"

GAME_FN(0x5b5010, CDECLCALL, uint32_t, Cpu_WantsTerrain, (const uint8_t *param))
{
    uint32_t index = (((uint32_t)param[2]) & 1u) * 849u;
    uint32_t value = (&FieldPlace_Card)[index];
    return (value & 0xfffu) == 0u;
}
