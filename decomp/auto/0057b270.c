#include "../types/duel.h"

/* the target must be a face-up trap card on the table */
GAME_FN(0x57b270, CDECLCALL, uint32_t, Target_RemoveTrap, (uint32_t unused, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t offset = place * 0x90 + player * 0xd44;
    uint8_t *entry = (uint8_t *)ADDR(Place_Card) + offset;
    uint32_t id = *(uint16_t *)entry & 0xfff;

    if (id != 0 &&
        (int32_t)place >= PLACE_SPELL &&
        (int32_t)place <= PLACE_FIELD &&
        (*(uint8_t *)(entry + 6) & 2) != 0) {
        uint32_t type = CALL(Card_Type, id);
        return (uint16_t)type == TYPE_TRAP ? 1 : 0;
    }
    return 0;
}
