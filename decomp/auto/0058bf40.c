#include "../decomp.h"

/* Processes a card-slot table according to the current global mode byte. */
GAME_FN(0x58bf40, CDECLCALL, uint16_t, sub_58bf40, (uint8_t *param))
{
    uint8_t mode;
    uint8_t *table;
    uint32_t outer;
    uint32_t i;

    if ((FIELD(uint8_t, param, 4) & 4) != 0)
        return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    table = (uint8_t *)&GAME_VAR(uint8_t, Place_Card);

    if (mode == 0x7f) {
        uint32_t count = 0;

        for (outer = 0; outer < 2; outer++) {
            uint8_t *base = table + (outer & 1) * 0xd44;

            for (i = 0; i < 5; i++) {
                uint8_t *rec = base + i * 0x90;

                if ((FIELD(uint32_t, rec, 0) & 0xfff) != 0) {
                    if ((FIELD(uint8_t, rec, 6) & 2) != 0) {
                        uint32_t id = FIELD(uint16_t, rec, 0) & 0xfff;
                        if (CALL(Card_IsEffectMonster, id) != 0)
                            count++;
                    }
                }
            }
        }

        if (count > 0) {
            uint32_t side = 1u - (FIELD(uint8_t, param, 2) & 1u);
            CALL(Player_TakeDamage, side, (int32_t)(count * 500u));
        }
        return 0;
    }

    if (mode == 0x80) {
        for (outer = 0; outer < 2; outer++) {
            uint32_t side;
            uint8_t *base;

            if (outer == 0)
                side = 1u - (FIELD(uint8_t, param, 2) & 1u);
            else
                side = FIELD(uint8_t, param, 2) & 1u;

            base = table + (side & 1u) * 0xd44;

            for (i = 0; i < 5; i++) {
                uint8_t *rec = base + i * 0x90;

                if ((FIELD(uint32_t, rec, 0) & 0xfff) != 0) {
                    uint16_t flags = FIELD(uint16_t, rec, 6);

                    if ((flags & 2u) == 0 && (flags & 1u) != 0) {
                        CALL(Place_TurnOverBy, (uint32_t)(uintptr_t)param, side, i, 0u);
                    }
                }
            }
        }
        return 0x7f;
    }

    return 0;
}
