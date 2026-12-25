#include "../decomp.h"

/* removes an entry from one of two 4-byte-word banks, shifting later entries down */
GAME_FN(0x56c720, CDECLCALL, uint32_t, Bank_RemoveIndex, (uint32_t selector, int32_t index)) {
    uint32_t sel = selector & 1u;
    uint16_t *countp = &GAME_VAR(uint16_t, Player_GraveCount) + sel * 0x6a2u;
    uint32_t count = (uint32_t)*countp;

    if (index >= (int32_t)(count & 0xffu)) {
        return 0;
    }

    uint32_t updated = ((((count - 1u) ^ count) & 0xffu) ^ count) & 0xffffu;
    *countp = (uint16_t)updated;

    if (index >= (int32_t)(updated & 0xffu)) {
        return 1;
    }

    int32_t i = index;
    uint32_t addr = Player_Grave + ((uint32_t)i + 849u * sel) * 4u;

    do {
        CALL(CopyWord_5675c0, (uint32_t *)addr, (uint32_t *)(addr + 4u));
        uint32_t new_count = (uint32_t)(*countp & 0xffu);
        i++;
        addr += 4u;
        if (i >= (int32_t)new_count) {
            break;
        }
    } while (1);

    return 1;
}
