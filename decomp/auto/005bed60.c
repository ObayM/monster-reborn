#include "../decomp.h"

GAME_FN(0x5bed60, CDECLCALL, void, Record_AddLoss, (uint32_t idx)) {
    uint32_t v = GAME_VAR(uint32_t, ADDR(Record_Results) + idx * 4);
    if ((v & 0x3ff800) < 0x3ff800) {
        GAME_VAR(uint32_t, ADDR(Record_Results) + idx * 4) = ((((v & 0xfffff800) + 0x800) ^ v) & 0x3ff800) ^ v;
    }
}
