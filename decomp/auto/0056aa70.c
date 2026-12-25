#include "../decomp.h"

/* Counts the face up monsters of the same name in both players' monster zones, the other player's side first */
GAME_FN(0x56aa70, CDECLCALL, int32_t, Field_CountSameName, (uint32_t player, uint32_t place)) {
    uint32_t idx = (player & 1) * 0xd44 + place * 0x90;
    uint16_t id = *(uint16_t *)(uintptr_t)(ADDR(Place_Card) + idx);
    uint8_t flags = *(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + idx);

    id &= 0xfff;
    if ((flags & 2) == 0) return 0;
    if (id == 0) return 0;

    int32_t count = 0;
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t pos = 0; pos < 5; pos++) {
            uint32_t owner;
            int skip;
            if (side == 0) {
                owner = 1 - player;
                skip = (player == owner);
            } else {
                owner = player;
                skip = 1;
            }
            /* 1 - player never equals player, so on this pass nothing is skipped */
            if (skip && place == pos) continue;

            uint32_t spot = pos * 0x90 + (owner & 1) * 0xd44;
            uint16_t other_id = *(uint16_t *)(uintptr_t)(ADDR(Place_Card) + spot) & 0xfff;
            if (other_id != 0 && (*(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + spot) & 2) != 0) {
                if (CALL(Card_SameName, (uint32_t)other_id, (uint32_t)id) != 0)
                    count++;
            }
        }
    }
    return count;
}
