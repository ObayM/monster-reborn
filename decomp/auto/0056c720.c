#include "../types/duel.h"

GAME_FN(0x56c720, CDECLCALL, uint32_t, Grave_RemoveAt, (uint32_t selector, int32_t index)) {
    Player *player = PLAYER_OF(selector);
    uint16_t counts = *(uint16_t *)&player->grave_count;
    if (index >= (int32_t)player->grave_count)
        return 0;

    /* the byte above the count belongs to the next field and goes back unchanged */
    uint16_t remaining = (uint16_t)((counts & 0xff00) | ((counts - 1) & 0xff));
    *(uint16_t *)&player->grave_count = remaining;
    if (index >= (int32_t)(remaining & 0xff))
        return 1;

    /* close the gap; the count is read again after every copy */
    for (int32_t i = index; i < (int32_t)player->grave_count; i++)
        CALL(Card_Copy, &player->grave[i], &player->grave[i + 1]);
    return 1;
}
