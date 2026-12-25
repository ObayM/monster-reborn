#include "../decomp.h"

static int Slot_IsUsable_5b5720(uint32_t side, uint32_t idx)
{
    uint32_t off = side * 0xd44u + idx * 0x90u;

    if ((FIELD(uint32_t, (uint8_t *)Place_Card, off) & 0xfffu) == 0)
        return 0;
    if ((FIELD(uint8_t, (uint8_t *)Place_Flags, off) & 1u) != 0)
        return 0;
    return 1;
}

/* scans both sides' slots for a value that falls between the computed bounds */
GAME_FN(0x5b5720, CDECLCALL, uint32_t, sub_5b5720, (uint8_t *param))
{
    uint32_t side = param[2] & 1u;
    int32_t count = (int32_t)CALL(Field_CountMonsters, 1u - side);

    if (count > 0) {
        int32_t best = 0;
        uint32_t i;

        for (i = 0; i < 5; ++i) {
            side = param[2] & 1u;
            if (Slot_IsUsable_5b5720(side, i)) {
                int32_t v = (int32_t)CALL(Monster_Attack, side, i);
                if (best <= v) {
                    uint32_t side_again = param[2] & 1u;
                    best = (int32_t)CALL(Monster_Attack, side_again, i);
                }
            }
        }

        for (i = 0; i < 5; ++i) {
            uint8_t *out = (uint8_t *)guest_frame() + 0x10;
            uint32_t other;

            side = param[2] & 1u;
            other = 1u - side;
            if (Slot_IsUsable_5b5720(other, i)) {
                (void)CALL(Monster_CalcStats, other, i, out);
                if ((int32_t)FIELD(uint32_t, out, 4) >= best &&
                    (int32_t)FIELD(uint32_t, out, 8) < best) {
                    return 1u;
                }
            }
        }
    }

    return 0u;
}
