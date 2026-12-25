#include "../types/duel.h"

/* Ultimate Offering works in its owner's main phase or during the other player's battle phase */
GAME_FN(0x580870, CDECLCALL, uint32_t, CanUse_UltimateOffering,
        (Effect *effect, uint32_t unused, uint32_t flag)) {
    uint16_t from;
    uint16_t state;

    if (flag != 0)
        return 0;

    from = effect->from;
    state = GAME_VAR(uint16_t, ADDR(Duel_Phase));

    if ((from ^ state) & 1) {
        if ((state & 0xe) != 6)
            goto finish;
    } else {
        if ((state & 0xe) != 4 && (state & 0xe) != 8)
            goto finish;
    }

    uint32_t index = from & 1;
    uint32_t i = 0;
    uint32_t count = *(uint8_t *)(ADDR(Player_HandCount) + index * 0xd44);

    if (count != 0) {
        do {
            uint16_t entry = *(uint16_t *)(ADDR(Player_Hand) + (index * 0x351 + i) * 4);

            if (CALL(Summon_CheckNormal, index, entry & 0xfff) != 0)
                return 2;

            i++;
            index = FIELD(uint8_t, effect, 2) & 1;
            count = *(uint8_t *)(ADDR(Player_HandCount) + index * 0xd44);
        } while ((int32_t)i < (int32_t)count);
    }

finish:
    from = effect->from;
    return (from & 0x3000) != 0x1000;
}
