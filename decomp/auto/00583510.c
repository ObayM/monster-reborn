#include "../decomp.h"

/* validates a card play against the board state and, on success, updates it and posts an event */
GAME_FN(0x583510, CDECLCALL, uint32_t, sub_583510, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t sel = param_2 & 1;
    uint32_t off = sel * 0xd44u + param_3 * 0x90u;
    uint32_t card = *(uint32_t *)(0xa55d74u + off);
    uint32_t id = card & 0xfffu;
    if ((uint16_t)CALL_CDECL(0x4022e0, id) != 0x4b1) return 1;
    if ((int32_t)param_3 > 4) return 1;
    if (*(uint8_t *)(0xa55d7au + off) & 2) return 1;
    uint32_t val = *(uint32_t *)(0xa55d74u + off);
    uint32_t extra = ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2;
    if (CALL_CDECL(0x56b440, id, extra) != 0) return 1;
    if (!(*(uint8_t *)(0xa55d7au + off) & 1)) {
        CALL_CDECL(0x575190, param_2, param_3, 0, 0, id);
    }
    CALL_CDECL(0x574f40, param_1, param_2, param_3, 0);
    uint32_t r = CALL_CDECL(0x578390, param_2, id, param_3);
    uint16_t w = *(uint16_t *)(param_1 + 2);
    uint32_t ecx = ((uint32_t)(uint8_t)w >> 1) & 0x1fu;
    uint32_t ev = ((r & 0xffff0000u) | w) << 15;
    ev |= 0xb1u;
    CALL_CDECL(0x5b9170, ev, ecx, 1, 0);
    *(uint8_t *)(param_1 + 4) |= 0x0e;
    return 0;
}
