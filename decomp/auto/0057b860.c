#include "../types/duel.h"

/* A monster can be named by Makiu if it's a face up Summoned Skull or a Fiend. */
GAME_FN(0x57b860, CDECLCALL, uint32_t, Target_Makiu, (uint32_t effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t owner = spot & 1;
    uint32_t offset = place * 0x90 + owner * 0xd44;
    uint16_t word = *(uint16_t *)(uintptr_t)(ADDR(Place_Card) + offset);
    uint32_t card_id = word & 0xfff;
    uint8_t flag = *(uint8_t *)(effect + 2);

    if (player != (uint32_t)(flag & 1)) return 0;
    if (place >= 5) return 0;
    if ((*(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2) == 0) return 0;
    if (card_id == 0) return 0;

    if (CALL(Place_CanBeTargeted, player, place) == 0) return 0;

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SUMMONED_SKULL) return 1;

    if ((uint16_t)CALL(Monster_Race, player, place) == 0x13) return 1;

    return 0;
}
