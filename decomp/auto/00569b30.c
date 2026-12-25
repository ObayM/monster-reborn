#include "../decomp.h"

/* active cards of this kind that have counted fewer than limit turns */
GAME_FN(0x569b30, CDECLCALL, int32_t, Field_CountActiveBelow, (uint32_t player, int32_t id, int32_t limit)) {
    int32_t count = 0;
    int i;
    uint8_t *p = (uint8_t *)(ADDR(SpellPlace_Card) + (player & 1) * 0xd44);
    for (i = 6; i != 0; i--, p += 0x90) {
        uint32_t v = *(uint32_t *)p;
        uint32_t idx = v & 0xfff;
        if (idx == 0) continue;
        if ((uint16_t)CALL(Card_Kind, idx) != (uint16_t)id) continue;
        {
            uint32_t f = *(uint32_t *)(p + 0x8c);
            uint32_t b = p[6];
            if ((((b >> 1) & ~(f >> 5) & ~(f >> 1)) & 1) == 0) continue;
        }
        v = *(uint32_t *)p;
        if (CALL(Card_IsProhibited, idx, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) != 0) continue;
        if ((int32_t)((p[6] >> 2) & 0xf) < limit) count++;
    }
    return count;
}
