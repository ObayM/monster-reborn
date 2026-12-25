#include "../types/duel.h"

GAME_FN(0x58ba80, CDECLCALL, uint16_t, Run_BackupSoldier, (Effect *effect)) {
    uint16_t flags = effect->flags;
    if (flags & 4)
        return 0;
    if ((flags & 0xe000) == 0)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    uint32_t index = flags >> 13;
    uint16_t serial = effect->targets[index - 1];
    int32_t card_index = (int32_t)CALL(Grave_FindCopy, FIELD(uint8_t, effect, 2) & 1, serial);
    if (card_index >= 0) {
        uint32_t card = CALL(Card_At, FIELD(uint8_t, effect, 2) & 1, PLACE_GRAVE, card_index);
        CALL(Grave_ToHandBy, effect, FIELD(uint8_t, effect, 2) & 1, card);
    }

    uint16_t current = effect->flags;
    effect->flags = (uint16_t)(((current & 0xe000) - 1) ^ (~current & 0x1fff));
    return 0x80;
}
