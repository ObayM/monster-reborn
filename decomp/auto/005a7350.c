#include "../decomp.h"

/* validates a card table entry and runs the associated event/update sequence */
GAME_FN(0x5a7350, CDECLCALL, int32_t, sub_5a7350, (uint32_t cardId)) {
    int32_t slot = (int32_t)CALL_CDECL(0x5709f0, cardId, 0x57d);
    if (slot < 0) {
        return 1;
    }

    uint32_t parity = cardId & 1u;
    uint16_t entry = *(uint16_t *)(0xa563f0u + (uint32_t)slot * 2u + parity * 0xd44u);

    if ((entry & 0x00f0u) != 0) {
        return 1;
    }

    uint32_t value = (entry >> 8) & 0xffu;

    CALL_CDECL(0x5797c0, cardId, 0x57d, 0);

    if (CALL_CDECL(0x570b40, cardId) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x56a000, cardId) == 0) {
        return 0;
    }
    if ((int32_t)CALL_CDECL(0x568ad0, cardId, value) < 0) {
        return 0;
    }

    uint32_t cardEventId = CALL_CDECL(0x402460, 0x57d);
    CALL_CDECL(0x5783c0, cardId, 0xe, cardEventId, value);

    uint32_t result = CALL_CDECL(0x568ad0, cardId, value, 1, 1, 0x20, 0xe, cardId);
    uint32_t target = 0xa566f0u + (result + parity * 0x351u) * 4u;

    CALL_CDECL(0x5ada20, cardId, target, 1, 1, 0x20, 0xe, cardId);
    return 0;
}
