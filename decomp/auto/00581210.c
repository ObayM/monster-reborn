#include "../decomp.h"

/* Checks whether a card/state can be used based on its fields, card ID, and per-side slot state. */
GAME_FN(0x581210, CDECLCALL, uint32_t, Card_CanUse_581210,
        (uint8_t *state, uint32_t unused, uint32_t arg3))
{
    uint16_t wordFlags;
    uint8_t mode;
    uint32_t id;

    (void)unused;

    if (arg3 != 0)
        return 0;

    wordFlags = FIELD(uint16_t, state, 2);
    if ((wordFlags & 0xfc0u) != 0x480u)
        return 0;

    mode = FIELD(uint8_t, state, 0x10);
    if (mode == (uint8_t)(wordFlags & 1u))
        return 0;

    id = CALL(Card_GetId, (uint32_t)FIELD(uint16_t, state, 0)) & 0xffffu;

    if (id == 0x2adu) {
        uint32_t bit = FIELD(uint8_t, state, 2) & 1u;
        uint32_t sel = (0xffffffffu - bit) & 1u;
        uint8_t *entry = (uint8_t *)&GAME_VAR(uint8_t, 0x00a55d7a) + sel * 0xd44u;
        int i;

        for (i = 0; i < 5; ++i, entry += 0x90) {
            if ((FIELD(uint32_t, entry - 6, 0) & 0xfffu) != 0u) {
                uint16_t v = FIELD(uint16_t, entry, 0);
                if ((v & 2u) != 0u && (v & 1u) == 0u)
                    return 1;
            }
        }
        return 0;
    }

    if (id == 0x3deu) {
        uint32_t bit = FIELD(uint8_t, state, 2) & 1u;

        if (CALL(CountActiveSlots_569d50, bit) == 0u)
            return 0;

        bit = FIELD(uint8_t, state, 2) & 1u;
        return CALL(CountActiveSlots_56a000, bit) != 0u;
    }

    if (id == 0x420u) {
        uint32_t bit = FIELD(uint8_t, state, 2) & 1u;
        uint32_t sel = (0xffffffffu - bit) & 1u;
        uint8_t *entry = (uint8_t *)&GAME_VAR(uint8_t, 0x00a55d7a) + sel * 0xd44u;
        int i;

        for (i = 0; i < 5; ++i, entry += 0x90) {
            if ((FIELD(uint32_t, entry - 6, 0) & 0xfffu) != 0u &&
                (FIELD(uint8_t, entry, 0) & 1u) == 0u)
                return 1;
        }
        return 0;
    }

    return 0;
}
