#include "../decomp.h"

/* validates a packet buffer and dispatches a response, returning 0x7f on success */
GAME_FN(0x58e4e0, CDECLCALL, uint16_t, sub_58e4e0, (uint8_t *param_1, uint32_t param_2)) {
    uint8_t *p = param_1;
    if ((*(uint8_t *)(p + 4) & 0x4) != 0)
        return 0;
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80)
        return 0;
    uint32_t r = CALL(Effect_CanActivate, (uint32_t)p, param_2, 0);
    if (r == 0)
        return 0;
    if ((*(uint16_t *)(p + 4) & 0xe000) != 0x4000)
        return r & 0xffff0000u;
    uint32_t packed = ((uint32_t)*(uint16_t *)(p + 8) << 16) | (uint32_t)*(uint16_t *)(p + 6);
    uint32_t bit = (packed >> 12) & 1u;
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = packed;
    if (CALL(Grave_FindCard, bit, (uint32_t)slot) != 0) {
        uint32_t rr = CALL(Summon_SpecialAsk, (uint32_t)(*(uint8_t *)(p + 2) & 1), (uint32_t)slot, 1, 0x20, 0xe, bit);
        return (rr & 0xffff0000u) | 0x7f;
    }
    return 0x7f;
}
