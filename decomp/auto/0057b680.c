#include "../decomp.h"

/* Validates a side/index against the current unit type and checks a global state table */
GAME_FN(0x57b680, CDECLCALL, uint32_t, sub_57b680, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xffu;
    int32_t idx = (int32_t)((param_2 >> 8) & 0xffu);

    if (idx >= 5) return 0;
    if (side == ((*(uint8_t *)((uint8_t *)param_1 + 2)) & 1u)) return 0;

    uint32_t r = CALL(Place_CanBeTargeted, side, idx);
    if (r == 0) return 0;

    uint32_t value = (r & 0xffff0000u) | (uint32_t)(*(uint16_t *)param_1);
    uint32_t bits = CALL(Card_Type, value);
    if ((uint16_t)bits == 0x16u) {
        if (CALL(Monster_IgnoresSpells, side, idx) != 0) return 0;
    }

    uint32_t maskedSide = side & 1u;
    uint32_t offset = (uint32_t)idx * 0x90u + maskedSide * 0xd44u;
    uint32_t entry = *(const uint32_t *)(uintptr_t)(Place_Card + offset);
    return ((entry & 0xfffu) != 0) ? 1u : 0u;
}
