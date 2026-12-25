#include "../decomp.h"

/* fills a card's evaluation output: falls back to a default 1000/1900 value for cards without a special flag */
GAME_FN(0x5addc0, CDECLCALL, void, sub_5addc0, (uint32_t player, int32_t idx, uint8_t *out)) {
    uint32_t sel = player & 1u;
    uint32_t off = (uint32_t)idx * 0x90u + sel * 0xd44u;

    if ((*((uint8_t *)Place_Flags + off) & 2) == 0) {
        uint16_t raw = *(uint16_t *)((uint8_t *)Place_Card + off);
        uint16_t r = (uint16_t)CALL(Card_Level, (uint32_t)(raw & 0xfffu));
        uint32_t v = (r <= 4u) ? 1000u : 0x76cu;
        *(uint32_t *)(out + 4) = v;
        *(uint32_t *)(out + 8) = v;
        *(uint16_t *)(out + 2) = 0;
        *(uint16_t *)(out + 0) = 0;
    } else {
        CALL(Monster_CalcStats, player, (uint32_t)idx, (uint32_t)(uintptr_t)out);
    }
}
