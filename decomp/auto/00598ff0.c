#include "../types/duel.h"

GAME_FN(0x598ff0, CDECLCALL, uint32_t, Ritual_HandLevels, (uint32_t selector, uint32_t match)) {
    Player *player = PLAYER_OF(selector);
    uint16_t target = (uint16_t)match;
    uint32_t sum = 0;
    uint32_t seen = 0;

    if (player->hand_count == 0) {
        return 0;
    }

    for (int32_t i = 0; i < (int32_t)player->hand_count; i++) {
        uint32_t kind = player->hand[i].id;

        if (seen == 0 && kind == target) {
            seen = 1;
        } else {
            sum += CALL(Card_Level, kind) & 0xffff;
            if (kind == target) {
                seen = 1;
            }
        }
    }
    return sum;
}
