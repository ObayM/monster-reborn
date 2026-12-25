#include "../decomp.h"

/* validates a card action, fires the effect callback; always yields 0 in AX */
GAME_FN(0x58f2d0, CDECLCALL, uint16_t, sub_58f2d0, (uint8_t *param_1)) {
    if (param_1[4] & 0x4) return 0;
    if (CALL(Effect_TargetIsThere, param_1, 0, 0) == 0) return 0;

    uint32_t v = CALL(Effect_GetTarget, param_1, 0);
    uint32_t esi = v & 0xff;
    uint32_t edi = (v >> 8) & 0xff;
    if (CALL(Effect_GetsPastBigShieldGardna, param_1, esi, edi) == 0) return 0;

    uint8_t *entry_ptr = (uint8_t *)Place_Card + edi * 0x90 + (esi & 1) * 0xd44;
    uint32_t entry = *(const uint32_t *)entry_ptr;
    if ((entry & 0xfff) == 0) return entry & 0xffff0000u;

    uint32_t idx = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = idx;

    if (CALL(Place_BanishBy, param_1, esi, edi, 0x40) == 0) return 0;

    uint32_t last;
    uint32_t id1 = CALL(Card_Kind, (uint32_t)(*(const uint16_t *)entry_ptr) & 0xfffu);
    if ((id1 & 0xffffu) < 0x780u) {
        last = id1;
    } else {
        uint32_t id2 = CALL(Card_Kind, (uint32_t)(*(const uint16_t *)entry_ptr) & 0xfffu);
        if ((id2 & 0xffffu) <= 0x783u) return id2 & 0xffff0000u;
        last = id2;
    }

    uint32_t arg1 = param_1[2] & 1;
    uint32_t arg2 = (last & 0xffff0000u) | (uint32_t)(*(const uint16_t *)param_1);
    uint32_t arg3 = ((uint32_t)(*(const uint8_t *)((uint8_t *)guest_frame() + 0x14)) << 8) | 0x23u;
    uint32_t r = CALL(Player_AddMark, arg1, arg2, arg3);
    return r & 0xffff0000u;
}
