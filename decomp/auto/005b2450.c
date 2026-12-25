#include "../decomp.h"

GAME_FN(0x5b2450, CDECLCALL, uint32_t, Cpu_WantsTorrentialTribute, (uint32_t param_1)) {
    uint32_t count = (GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7f;
    int32_t i = 0;

    if ((int32_t)count > 0) {
        uint32_t entry = Trigger_Places;
        do {
            uint8_t b = *(uint8_t *)(Trigger_Kinds + (uint32_t)i);
            if (b >= 5 && b <= 7) {
                uint8_t p = *(uint8_t *)(param_1 + 2);
                uint8_t q = *(uint8_t *)(entry + 1);
                if (((p ^ q) & 1) == 0) {
                    return 0;
                }
            }
            i++;
            entry += 4;
        } while (i < (int32_t)count);
    }

    uint32_t r = CALL(Cpu_CompareFields, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1));
    return (int32_t)r < 0 ? 1u : 0u;
}
