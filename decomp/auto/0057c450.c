#include "../decomp.h"

/* returns a card-id-based value (1000, 500, 5000, ...) or a call result for some ids */
GAME_FN(0x57c450, CDECLCALL, uint32_t, Card_GetValue_57c450, (uint32_t player, uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    switch (id) {
    case 0x191:
    case 0x3ba:
    case 0x406:
    case 0x42e:
    case 0x42f:
    case 0x49f:
        return 1000;
    case 0x1a3:
        return 5000;
    case 0x1f9:
        return 3000;
    case 0x3f9:
    case 0x489:
        return 500;
    case 0x488:
        return 800;
    case 0x404:
    case 0x4bc: {
        uint32_t p = player & 1;
        uint32_t v = GAME_VAR(uint16_t, 0xa55d64 + p * 3396);
        return CALL_CDECL(0x5be070, v);
    }
    default:
        return 0;
    }
}
