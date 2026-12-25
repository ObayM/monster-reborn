#include "../types/duel.h"

// whether the computer wants Aqua Chorus: it has a face up monster and another one with the same name
GAME_FN(0x5b22a0, CDECLCALL, uint32_t, Cpu_WantsAquaChorus, (Effect *effect)) {
    uint32_t offset = 0;
    uint32_t place = 0;

    do {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t table_offset = offset + player * 0xd44;

        if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + table_offset) & 0xfff) != 0 &&
            (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + table_offset) & 2) != 0) {
            int32_t same_name_count = (int32_t)CALL(Field_CountSameName, player, place);
            if (same_name_count > 0)
                return 1;
        }

        offset += 0x90;
        place++;
    } while (offset < 0x2d0);

    return 0;
}
